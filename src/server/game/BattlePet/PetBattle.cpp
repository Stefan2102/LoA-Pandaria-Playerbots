/*
* This file is part of the Pandaria 5.4.8 Project. See THANKS file for Copyright information
*
* This program is free software; you can redistribute it and/or modify it
* under the terms of the GNU General Public License as published by the
* Free Software Foundation; either version 2 of the License, or (at your
* option) any later version.
*
* This program is distributed in the hope that it will be useful, but WITHOUT
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
* more details.
*
* You should have received a copy of the GNU General Public License along
* with this program. If not, see <http://www.gnu.org/licenses/>.
*/

#include "PetBattle.h"
#include "BattlePetAbilityEffect.h"
#include "BattlePetMgr.h"
#include "BattlePetSpawnMgr.h"
#include "Chat.h"
#include "Containers.h"
#include "DB2Enums.h"
#include "Map.h"
#include "MapManager.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "Random.h"
#include "WorldSession.h"

void PetBattleTeam::AddPlayer(Player* player)
{
    m_owner = player;
    m_ownerGuid = player->GetGUID();

    // add player loadout battle pets to team
    int8 localIndex = 0;
    for (uint8 i = 0; i < BATTLE_PET_MAX_LOADOUT_SLOTS; i++)
    {
        uint64 battlePetId = player->GetBattlePetMgr().GetLoadoutSlot(i);
        if (!battlePetId)
            continue;

        auto battlePet = player->GetBattlePetMgr().GetBattlePet(battlePetId);
        if (!battlePet || !battlePet->IsAlive())
            continue;

        // bind pet battle information to battle pet
        battlePet->SetBattleInfo(m_petBattle, m_teamIndex, ConvertToGlobalIndex(localIndex++));
        battlePet->InitialiseAbilities();

        BattlePets.push_back(battlePet);
    }

    // the player confirms it or chooses another one before the battle begins
    m_activePet = GetPet(0);
}

void PetBattleTeam::AddWildBattlePet(Creature* creature)
{
    auto wildBattlePet = sBattlePetSpawnMgr->GetWildBattlePet(creature);
    ASSERT(wildBattlePet);

    m_creatureGuid = creature->GetGUID();
    m_wildBattlePetMapId = creature->GetMapId();

    AddComputerPet(wildBattlePet->Species, wildBattlePet->Level, wildBattlePet->Quality, wildBattlePet->Breed);

    // other pets of the zone join the battle at higher levels, but the ones that can't be tamed always fight alone
    uint8 teamSize = 1;
    if (!(wildBattlePet->Species->Flags & BATTLE_PET_FLAG_NOT_TAMEABLE))
    {
        if (wildBattlePet->Level >= 15)
            teamSize = 3;
        else if (wildBattlePet->Level >= 5)
            teamSize = 2;
    }

    while (BattlePets.size() < teamSize)
    {
        WildBattlePet teamMember = sBattlePetSpawnMgr->GenerateTeamMember(creature);
        if (!teamMember.Species)
            break;

        AddComputerPet(teamMember.Species, teamMember.Level, teamMember.Quality, teamMember.Breed);
    }

    SelectFrontPet(GetPet(0));
}

void PetBattleTeam::AddTrainer(Creature* trainer)
{
    auto trainerTeam = sObjectMgr->GetPetBattleTrainerTeam(trainer->GetEntry());
    ASSERT(trainerTeam && !trainerTeam->empty());

    m_creatureGuid = trainer->GetGUID();
    m_trainerEntry = trainer->GetEntry();
    m_trainerDisplayId = trainer->GetDisplayId();

    for (auto&& member : *trainerTeam)
    {
        if (BattlePets.size() >= PET_BATTLE_MAX_TEAM_PETS)
            break;

        AddComputerPet(sBattlePetSpeciesStore.LookupEntry(member.Species), member.Level, member.Quality, member.Breed);
    }

    SelectFrontPet(GetPet(0));
}

void PetBattleTeam::AddComputerPet(BattlePetSpeciesEntry const* speciesEntry, uint8 level, uint8 quality, uint8 breed)
{
    m_computerPets.emplace_back(new BattlePet(0, speciesEntry->SpeciesId, speciesEntry->FamilyId, level, quality, breed));

    auto battlePet = m_computerPets.back().get();
    battlePet->SetBattleInfo(m_petBattle, m_teamIndex, ConvertToGlobalIndex(BattlePets.size()));
    battlePet->InitialiseAbilities(true);

    BattlePets.push_back(battlePet);
}

void PetBattleTeam::ActivePetPrepareCast(uint32 abilityId)
{
    if (!abilityId)
        return;

    auto abilityInfo = GetBattlePetAbilityInfo(abilityId);
    if (!abilityInfo)
        return;

    ActiveAbility.AbilityId = abilityId;
    ActiveAbility.TurnsPassed = 1;
    ActiveAbility.TurnsTotal = abilityInfo->MaxDuration;
}

bool PetBattleTeam::CanActivePetCast(uint32 abilityId) const
{
    if (HasMultipleTurnAbility() || !CanAct())
        return false;

    if (!sBattlePetAbilityStore.LookupEntry(abilityId))
        return false;

    // make sure active pet has ability and it isn't on cooldown
    for (uint8 i = 0; i < BATTLE_PET_MAX_ABILITIES; i++)
        if (m_activePet->Abilities[i] && m_activePet->Abilities[i]->AbilityId == abilityId && m_activePet->Abilities[i]->Cooldown <= 0)
            return true;

    return false;
}

uint8 PetBattleTeam::GetTrapStatus() const
{
    if (m_petBattle->GetType() != PET_BATTLE_TYPE_PVE)
        return PET_BATTLE_TRAP_STATUS_NOT_CAPTURABLE;

    if (m_petBattle->IsTrainerBattle())
        return PET_BATTLE_TRAP_STATUS_CANT_TRAP_NPC_PET;

    if (m_teamIndex == PET_BATTLE_TEAM_OPPONENT)
        return PET_BATTLE_TRAP_STATUS_DISABLED;

    // player can only catch a single pet per battle
    if (m_petBattle->GetCagedPet())
        return PET_BATTLE_TRAP_STATUS_ALREADY_TRAPPED;

    auto target = m_petBattle->Opponent()->GetActivePet();
    if (!target->IsAlive())
        return PET_BATTLE_TRAP_STATUS_CANT_TRAP_DEAD_PET;

    if (HasBattlePetSpeciesFlag(target->GetSpecies(), BATTLE_PET_FLAG_NOT_TAMEABLE) || target->GetQuality() >= ITEM_QUALITY_LEGENDARY)
        return PET_BATTLE_TRAP_STATUS_NOT_CAPTURABLE;

    // only pets below 35% health can be caught
    if (target->GetCurrentHealth() * 100 >= target->GetMaxHealth() * 35)
        return PET_BATTLE_TRAP_STATUS_HEALTH_TOO_HIGH;

    // make sure player can store more battle pets
    auto& battlePetMgr = m_owner->GetBattlePetMgr();
    if (!battlePetMgr.CanStoreBattlePet(target->GetSpecies()))
        return PET_BATTLE_TRAP_STATUS_TOO_MANY_PETs;

    return battlePetMgr.HasTrap() ? PET_BATTLE_TRAP_STATUS_ENABLED : PET_BATTLE_TRAP_STATUS_NO_TRAP;
}

bool PetBattleTeam::CanSwap(BattlePet* battlePet) const
{
    if (battlePet && !battlePet->IsAlive())
        return false;

    // nothing can stop a dead front pet from being replaced
    if (!m_activePet->IsAlive())
        return true;

    if (HasMultipleTurnAbility())
        return false;

    // used for abilities such as Sticky Web (339)
    int8 activePet = m_activePet->GetGlobalIndex();
    if (m_petBattle->GetState(activePet, BATTLE_PET_STATE_SWAP_OUT_LOCK) || m_petBattle->GetState(activePet, BATTLE_PET_STATE_MECHANIC_WEBBED))
        return false;

    // used for abilities such as Banished (717)
    if (battlePet && m_petBattle->GetState(battlePet->GetGlobalIndex(), BATTLE_PET_STATE_SWAP_IN_LOCK))
        return false;

    return true;
}

bool PetBattleTeam::HasMultipleTurnAbility() const
{
    if (ActiveAbility.AbilityId && ActiveAbility.TurnsTotal != 1 && ActiveAbility.TurnsPassed <= ActiveAbility.TurnsTotal)
        return true;

    return false;
}

bool PetBattleTeam::CanAct() const
{
    int8 activePet = m_activePet->GetGlobalIndex();
    return !m_petBattle->GetState(activePet, BATTLE_PET_STATE_TURN_LOCK) && !m_petBattle->GetState(activePet, BATTLE_PET_STATE_MECHANIC_STUNNED);
}

void PetBattleTeam::DoCasts(int8 procType)
{
    auto abilityInfo = GetBattlePetAbilityInfo(ActiveAbility.AbilityId);
    if (!abilityInfo || !m_activePet->IsAlive() || !m_activePet->CanAct())
        return;

    m_petBattle->UseAbility(this, abilityInfo, procType);
}

void PetBattleTeam::GetAvaliablePets(BattlePetStore &avaliablePets) const
{
    for (auto&& battlePet : BattlePets)
    {
        if (!battlePet->IsAlive())
            continue;

        // make sure local pet can be swapped with active
        if (!CanSwap(battlePet))
            continue;

        avaliablePets.push_back(battlePet);
    }
}

// the pets that can take the place of the front pet
void PetBattleTeam::GetBackPets(BattlePetStore& backPets) const
{
    GetAvaliablePets(backPets);
    backPets.erase(std::remove(backPets.begin(), backPets.end(), m_activePet), backPets.end());
}

void PetBattleTeam::SetActivePet(BattlePet* battlePet)
{
    m_activePet = battlePet;
    SeenAction.insert(battlePet);
}

// chooses the pet that starts the battle
void PetBattleTeam::SelectFrontPet(BattlePet* battlePet)
{
    SetActivePet(battlePet);
    m_ready = true;
}

bool PetBattleTeam::HasLivingPet() const
{
    for (auto&& battlePet : BattlePets)
        if (battlePet->IsAlive())
            return true;

    return false;
}

// checks if a battle pet belongs to a pet battle team
bool PetBattleTeam::IsValidBattlePet(BattlePet* battlePet) const
{
    bool isValid = false;
    for (auto battlePetTeam : BattlePets)
        if (battlePetTeam == battlePet)
            isValid = true;

    return isValid;
}

uint8 PetBattleTeam::GetInputStatusFlags() const
{
    // no moves are possible until every dead front pet is replaced
    if (m_petBattle->HasDeadFrontPet())
    {
        if (!m_activePet->IsAlive())
        {
            BattlePetStore avaliablePets;
            GetAvaliablePets(avaliablePets);

            // the last living pet joins the battle without asking the player
            if (avaliablePets.size() > 1)
                return PET_BATTLE_TEAM_INPUT_FLAG_SELECT_NEW_PET;
        }

        uint8 lockFlags = PET_BATTLE_TEAM_INPUT_FLAG_LOCK_ABILITY_2 | PET_BATTLE_TEAM_INPUT_FLAG_LOCK_PET_SWAP;
        if (m_activePet->IsAlive() && ActiveAbility.AbilityId && ActiveAbility.TurnsPassed <= ActiveAbility.TurnsTotal)
            lockFlags |= PET_BATTLE_TEAM_INPUT_FLAG_LOCK_ABILITY_1;
        return lockFlags;
    }

    uint8 flags = PET_BATTLE_TEAM_INPUT_FLAG_NONE;

    // TODO: more checks probably required
    if (HasMultipleTurnAbility() || !CanAct())
        flags |= PET_BATTLE_TEAM_INPUT_FLAG_LOCK_ABILITY_2;

    if (!CanSwap())
        flags |= PET_BATTLE_TEAM_INPUT_FLAG_LOCK_PET_SWAP;

    return flags;
}

void PetBattleTeam::ResetActiveAbility()
{
    ActiveAbility.AbilityId = 0;
    ActiveAbility.TurnsPassed = 0;
    ActiveAbility.TurnsTotal = 0;
}

void PetBattleTeam::ReduceCooldowns()
{
    for (auto&& battlePet : BattlePets)
        for (uint8 i = 0; i < BATTLE_PET_MAX_ABILITIES; i++)
            if (battlePet->Abilities[i] && battlePet->Abilities[i]->Cooldown >= 0)
                battlePet->Abilities[i]->Cooldown--;
}

void PetBattleTeam::TurnFinished()
{
    // an ability that lasts multiple turns continues without a new move
    if (!HasMultipleTurnAbility())
        m_ready = false;
}

// chooses the next move of a team that no player controls
void PetBattleTeam::ChooseComputerMove()
{
    if (m_ready || IsControlledByPlayer())
        return;

    std::vector<uint32> avaliableAbilities;
    for (uint8 i = 0; i < BATTLE_PET_MAX_ABILITIES; i++)
        if (m_activePet->Abilities[i])
            if (CanActivePetCast(m_activePet->Abilities[i]->AbilityId))
                avaliableAbilities.push_back(m_activePet->Abilities[i]->AbilityId);

    // cast ability
    if (avaliableAbilities.size())
        SetPendingMove(PET_BATTLE_MOVE_TYPE_CAST, Trinity::Containers::SelectRandomContainerElement(avaliableAbilities), nullptr);
    // skip turn
    else
        SetPendingMove(PET_BATTLE_MOVE_TYPE_SWAP_OR_PASS, 0, nullptr);
}

void PetBattleTeam::SetPendingMove(uint8 moveType, uint32 abilityId, BattlePet* newActivePet)
{
    m_pendingMove.MoveType = moveType;
    m_pendingMove.AbilityId = abilityId;
    m_pendingMove.BattlePet = newActivePet;
    m_ready = true;
}

// -------------------------------------------------------------------------------

int8 PetBattleTeam::ConvertToGlobalIndex(int8 localPetIndex) const
{
    ASSERT(localPetIndex >= 0);
    ASSERT(localPetIndex < PET_BATTLE_MAX_TEAM_PETS);
    return localPetIndex + (m_teamIndex == PET_BATTLE_TEAM_CHALLANGER ? 0 : PET_BATTLE_MAX_TEAM_PETS);
}

int8 PetBattleTeam::ConvertToLocalIndex(int8 globalPetIndex) const
{
    ASSERT(globalPetIndex >= 0);
    ASSERT(globalPetIndex < (PET_BATTLE_MAX_TEAM_PETS * PET_BATTLE_MAX_TEAMS));
    return globalPetIndex - (m_teamIndex == PET_BATTLE_TEAM_CHALLANGER ? 0 : PET_BATTLE_MAX_TEAM_PETS);
}

BattlePet* PetBattleTeam::GetPet(uint32 index)
{
    // teams can have fewer pets than the maximum
    if (index >= BattlePets.size())
    {
        TC_LOG_ERROR("battlepets", "PetBattleTeam::GetPet invalid pet index %u", index);
        return nullptr;
    }
    return BattlePets[index];
}

// -------------------------------------------------------------------------------

PetBattle::PetBattle(uint32 battleId, PetBattleRequest const& request)
    : m_battleId(battleId), m_type(request.Type), m_request(request)
{
    // FIXME
    auto challengerTeam = new PetBattleTeam(this, PET_BATTLE_TEAM_CHALLANGER);
    challengerTeam->AddPlayer(request.Challenger);
    challengerTeam->ResetActiveAbility();

    m_teams[PET_BATTLE_TEAM_CHALLANGER] = challengerTeam;

    auto opponentTeam = new PetBattleTeam(this, PET_BATTLE_TEAM_OPPONENT);
    opponentTeam->ResetActiveAbility();

    if (m_type == PET_BATTLE_TYPE_PVE)
    {
        if (request.TrainerBattle)
            opponentTeam->AddTrainer(request.Opponent->ToCreature());
        else
            opponentTeam->AddWildBattlePet(request.Opponent->ToCreature());
    }
    else
        opponentTeam->AddPlayer(request.Opponent->ToPlayer());
    
    m_teams[PET_BATTLE_TEAM_OPPONENT] = opponentTeam;

    // the pets start with the passive abilities of their families, the client already sees the changed stats in the first update
    ResetTurns();
    for (auto&& team : m_teams)
        for (auto&& battlePet : team->BattlePets)
            Cast(battlePet->GetGlobalIndex(), GetBattlePetAbilityInfo(BATTLE_PET_ABILITY_INITIALISE), 1, PET_BATTLE_ABILITY_PROC_ON_NONE);

    // remember what the client knows, everything that changes later is sent
    for (auto&& team : m_teams)
    {
        for (auto&& battlePet : team->BattlePets)
        {
            PetStats& stats = m_petStats[battlePet->GetGlobalIndex()];
            stats.Speed = battlePet->GetSpeed();
            stats.MaxHealth = battlePet->GetMaxHealth();
        }
    }

    m_effects.clear();
    ResetTurns();

    // only valid at this point
    m_request.Challenger = nullptr;
    m_request.Opponent = nullptr;

    // players from the queue aren't there yet
    if (m_type != PET_BATTLE_TYPE_PVP_MATCHMAKING)
        for (auto&& team : m_teams)
            if (Player* player = team->GetOwner())
                SendFinalizeLocation(player);
}

PetBattle::~PetBattle()
{
    // clean up teams
    for (uint8 i = 0; i < PET_BATTLE_MAX_TEAMS; i++)
        delete m_teams[i];
}

// Players walk to their place before a duel, or are teleported to it from the queue. Returns true once all of them are there.
bool PetBattle::PlacePlayers()
{
    if (GetType() == PET_BATTLE_TYPE_PVE)
        return true;

    bool placed = true;
    for (auto&& team : m_teams)
    {
        if (team->IsPlaced())
            continue;

        // the battle begins with the next update
        placed = false;

        Player* player = team->GetOwner();
        if (GetType() == PET_BATTLE_TYPE_PVP_MATCHMAKING)
        {
            // still loading
            if (!player->IsInWorld() || player->IsBeingTeleported())
                continue;

            SendFinalizeLocation(player);
        }
        else if (!player->movespline->Finalized() && m_timer < PET_BATTLE_MAX_WALK_TIME)
            continue;

        uint8 enemyTeam = !team->GetTeamIndex();
        sPetBattleSystem->PreparePlayer(player, m_teams[enemyTeam]->GetOwner(), m_request.TeamPositions[enemyTeam]);
        team->SetPlaced();
    }

    return placed;
}

// ends a battle between players that hasn't been shown to them yet
void PetBattle::CancelBattle()
{
    m_ending = true;
    m_auras.clear();
    for (auto&& fieldStates : m_fieldStates)
        fieldStates.fill(0);

    for (auto&& team : m_teams)
    {
        for (auto&& battlePet : team->BattlePets)
            battlePet->LeaveBattle();

        // a player who hasn't arrived isn't rooted yet
        Player* player = team->GetOwner();
        if (team->IsPlaced())
            ReleasePlayer(player);
        else
            player->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED | UNIT_FLAG_IMMUNE_TO_NPC);
        player->GetSession()->SendPetBattleRequestFailed(PET_BATTLE_REQUEST_FAILED);
        sPetBattleSystem->ReturnPlayer(player);
    }

    m_state = PetBattleState::Finished;
}

// the player can move and fight again
void PetBattle::ReleasePlayer(Player* player)
{
    player->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED | UNIT_FLAG_IMMUNE_TO_NPC);
    player->SetControlled(false, UNIT_STATE_ROOT);
}

void PetBattle::StartBattle()
{
    m_timer = 0;

    // both front pets take their positions
    for (auto team : { Opponent(), Challenger() })
    {
        PetBattleEffect effect{ PET_BATTLE_EFFECT_ACTIVE_PET, team->GetActivePet()->GetGlobalIndex() };
        effect.SetActivePet(team->GetActivePet()->GetGlobalIndex());

        m_effects.push_back(effect);
    }

    for (auto&& team : m_teams)
    {
        if (Player* player = team->GetOwner())
        {
            player->GetBattlePetMgr().UnSummonCurrentBattlePet(true);
            SendFirstRound(player);
        }
    }

    m_effects.clear();

    for (auto&& team : m_teams)
        team->TurnFinished();

    ContinueBattle();
}

// waits for the next moves of the players
void PetBattle::ContinueBattle()
{
    m_state = PetBattleState::InProgress;
    m_timer = 0;

    for (auto&& team : m_teams)
        team->ChooseComputerMove();
}

bool PetBattle::HasDeadFrontPet() const
{
    for (auto&& team : m_teams)
        if (!team->GetActivePet()->IsAlive())
            return true;

    return false;
}

void PetBattle::EndBattle(PetBattleTeam* lostTeam, bool forfeit)
{
    if (std::this_thread::get_id() != sWorld->GetThreadId())
    {
        m_state = PetBattleState::Interrupted;
        return;
    }

    // a finished battle still exists until the next update of the battle system
    if (m_state == PetBattleState::Finished)
        return;

    if (!m_started && GetType() != PET_BATTLE_TYPE_PVE)
    {
        CancelBattle();
        return;
    }

    m_forfeited = forfeit;
    m_ending = true;

    // if no winning team is specified, battle was forcefully ended
    m_winningTeam = nullptr;
    if (lostTeam)
        m_winningTeam = m_teams[!lostTeam->GetTeamIndex()];

    m_auras.clear();
    for (auto&& fieldStates : m_fieldStates)
        fieldStates.fill(0);

    for (auto team : m_teams)
    {
        bool petDied = std::any_of(team->BattlePets.begin(), team->BattlePets.end(), [](BattlePet* battlePet) { return !battlePet->IsAlive(); });

        // this also makes the pets forget everything about the battle
        if (team == m_winningTeam && team->GetOwner())
            AwardPets(team);
        else
            for (auto&& battlePet : team->BattlePets)
                battlePet->LeaveBattle();

        if (auto player = team->GetOwner())
        {
            for (auto&& battlePet : team->BattlePets)
            {
                // giving up costs 10% of the remaining health, but not against other players
                if (m_winningTeam && team != m_winningTeam && forfeit && GetType() == PET_BATTLE_TYPE_PVE)
                    battlePet->SetCurrentHealth(battlePet->GetCurrentHealth() - CalculatePct(battlePet->GetCurrentHealth(), 10));

                // update battle pet clientside
                player->GetBattlePetMgr().SendBattlePetUpdate(battlePet, false);
            }

            if (m_winningTeam == team && GetType() == PET_BATTLE_TYPE_PVE)
                SaveCagedPet(player);

            // must happen first, this battle doesn't count for a streak without dead pets
            if (petDied)
                player->ResetCriterias(CRITERIA_RESET_TYPE_BATTLE_PET_DIED, 0);

            if (team == m_winningTeam)
            {
                // the first pet of the enemy decides about the species and the family
                auto enemy = lostTeam->BattlePets.front();
                player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_WIN_PET_BATTLE, enemy->GetSpecies(), uint32(1 << enemy->GetFamilty()), 0, player);
                GiveVictoryCredit(player);
            }
            else
                player->ResetCriterias(CRITERIA_RESET_TYPE_LOSE_PET_BATTLE, 0);

            ReleasePlayer(player);

            // the companion was sent away for the battle
            if (player->IsInWorld() && !player->GetSession()->PlayerLogout())
                player->GetBattlePetMgr().ResummonLastBattlePet();

            // alert client of pet battle end
            if (!m_winningTeam)
                // instant battle end
                SendFinished(player);
            else
                // delayed battle end and statistics are displayed
                SendFinalRound(player);

            // earlier when the player closes the statistics
            sPetBattleSystem->ReturnPlayer(player, m_winningTeam ? PET_BATTLE_RESULT_TIME : 0);
        }

        if (team->IsWild())
            sBattlePetSpawnMgr->LeftBattle(team->GetWildBattlePetMapId(), team->GetCreatureGuid(), team == lostTeam);
    }

    m_state = PetBattleState::Finished;
}

// the pets of a player who won the battle get back a part of their health and gain experience
void PetBattle::AwardPets(PetBattleTeam* team)
{
    // enemies that never had to fight don't give experience, the third one only gives half of it
    static float const slotModifiers[PET_BATTLE_MAX_TEAM_PETS] = { 1.0f, 1.0f, 0.5f };

    auto opponent = m_teams[!team->GetTeamIndex()];
    for (auto&& battlePet : team->BattlePets)
    {
        bool isAlive = battlePet->IsAlive();
        int32 startHealth = battlePet->States[BATTLE_PET_STATE_START_HEALTH];

        battlePet->LeaveBattle();

        // pets that died come back with the same half of the health they lost
        int32 lostHealth = startHealth - battlePet->GetCurrentHealth();
        if (lostHealth > 0)
            battlePet->SetCurrentHealth(battlePet->GetCurrentHealth() + lostHealth / 2);

        if (GetType() == PET_BATTLE_TYPE_PVP_DUEL || !isAlive || !team->SeenAction.count(battlePet))
            continue;

        uint32 xp = 0;
        for (size_t i = 0; i < opponent->BattlePets.size(); ++i)
        {
            if (!opponent->SeenAction.count(opponent->BattlePets[i]))
                continue;

            int32 level = opponent->BattlePets[i]->GetLevel();
            int32 levelDifference = level - battlePet->GetLevel();
            if (levelDifference >= -4)
                xp += (levelDifference + 5) * (level + 9) * slotModifiers[i] / team->SeenAction.size();
        }

        AddPct(xp, team->GetOwner()->GetTotalAuraModifier(SPELL_AURA_MOD_PET_XP_PCT));
        battlePet->GiveXP(xp);
    }
}

// the player keeps the caught pet after winning the battle
void PetBattle::SaveCagedPet(Player* player)
{
    auto battlePet = GetCagedPet();
    if (!battlePet || !player->GetBattlePetMgr().CanStoreBattlePet(battlePet->GetSpecies()))
        return;

    // level 16-20 pets lose 1 level when caught, higher ones lose 2
    uint8 level = battlePet->GetLevel();
    if (level > 20)
        level -= 2;
    else if (level > 15)
        level -= 1;

    player->GetBattlePetMgr().Create(battlePet->GetSpecies(), level, battlePet->GetBreed(), battlePet->GetQuality());
    player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_CAPTURE_BATTLE_PET, battlePet->GetSpecies(), uint32(1 << battlePet->GetFamilty()), 0, player);
    player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_CAPTURE_BATTLE_PET2, 1, 0, 0, player);
    // "Got one!" (31550, 31551, 31555, 31570 and the other variants) count a capture as this credit
    player->KilledMonsterCredit(65356);
}

// quest credit for winning a battle
void PetBattle::GiveVictoryCredit(Player* player)
{
    if (GetType() != PET_BATTLE_TYPE_PVE)
    {
        player->QuestObjectiveSatisfy(0, 1, QUEST_OBJECTIVE_WINPVPPETBATTLES);
        return;
    }

    for (auto&& battlePet : Opponent()->BattlePets)
        player->QuestObjectiveSatisfy(battlePet->GetSpecies(), 1, QUEST_OBJECTIVE_DEFEATBATTLEPET);

    if (IsTrainerBattle())
        player->QuestObjectiveSatisfy(Opponent()->GetTrainerEntry(), 1, QUEST_OBJECTIVE_WINPETBATTLEAGAINSTNPC, Opponent()->GetCreatureGuid());
    // "Learning the Ropes" (31308 and the other variants) counts a won battle against wild pets as this credit
    else
        player->KilledMonsterCredit(65355);
}

void PetBattle::HandleRound()
{
    m_round++;
    m_timer = 0;
    ResetTurns();

    for (auto&& team : m_teams)
    {
        for (auto&& battlePet : team->BattlePets)
        {
            battlePet->States[BATTLE_PET_STATE_CONDITION_WAS_DAMAGED_THIS_ROUND] = 0;
            battlePet->States[BATTLE_PET_STATE_CONDITION_DID_DAMAGE_THIS_ROUND] = 0;
        }
    }

    for (auto&& team : m_teams)
    {
        // forget the ability of the previous round, otherwise it would be cast again if the team doesn't use one now
        if (!team->HasMultipleTurnAbility())
            team->ResetActiveAbility();

        auto pendingMove = team->GetPendingMove();
        switch (pendingMove.MoveType)
        {
            case PET_BATTLE_MOVE_TYPE_REQUEST_LEAVE:
            case PET_BATTLE_MOVE_TYPE_LEAVE_PETBATTLE:
                break;
            case PET_BATTLE_MOVE_TYPE_CAST:
            {
                if (team->CanActivePetCast(pendingMove.AbilityId))
                    team->ActivePetPrepareCast(pendingMove.AbilityId);
                break;
            }
            case PET_BATTLE_MOVE_TYPE_CATCH:
            {
                if (team->GetTrapStatus() == PET_BATTLE_TRAP_STATUS_ENABLED)
                    team->ActivePetPrepareCast(team->GetOwner()->GetBattlePetMgr().GetTrapAbility());
                break;
            }
            case PET_BATTLE_MOVE_TYPE_SWAP_OR_PASS:
            {
                // passing the turn is a swap to the pet that is already in front
                SwapActivePet(pendingMove.BattlePet ? pendingMove.BattlePet : team->GetActivePet());
                break;
            }
            default:
                std::abort();
                break;
        }
    }

    for (auto&& team : m_teams)
        team->ReduceCooldowns();

    UpdateFirstTeam();
    auto firstTeam = [this]() { return m_teams[m_firstTeam]; };
    auto secondTeam = [this]() { return m_teams[!m_firstTeam]; };

    // cast abilities that have round start proc type (example: Deflection(490)), these can change who is first
    PetBattleTeam* startTeams[PET_BATTLE_MAX_TEAMS] = { firstTeam(), secondTeam() };
    for (auto&& team : startTeams)
        team->DoCasts(PET_BATTLE_ABILITY_PROC_ON_ROUND_START);

    // cast non proc abilities
    PetBattleTeam* castTeams[PET_BATTLE_MAX_TEAMS] = { firstTeam(), secondTeam() };
    for (auto&& team : castTeams)
        team->DoCasts();

    // -------------------------------------------------------------------------------

    // process active auras
    PetBattleEffect beginEffect{ PET_BATTLE_EFFECT_AURA_PROCESSING_BEGIN };
    beginEffect.SetNoTarget();
    m_effects.push_back(beginEffect);

    PetBattleTeamIndex auraTeam = m_firstTeam;
    ProcessAuras(auraTeam);
    ProcessAuras(auraTeam == PET_BATTLE_TEAM_CHALLANGER ? PET_BATTLE_TEAM_OPPONENT : PET_BATTLE_TEAM_CHALLANGER);

    PetBattleEffect endEffect{ PET_BATTLE_EFFECT_AURA_PROCESSING_END };
    endEffect.SetNoTarget();
    m_effects.push_back(endEffect);

    // cast abilities that have round end proc type
    PetBattleTeam* endTeams[PET_BATTLE_MAX_TEAMS] = { firstTeam(), secondTeam() };
    for (auto&& team : endTeams)
        team->DoCasts(PET_BATTLE_ABILITY_PROC_ON_ROUND_END);

    CastRoundEndProcs();

    // send stat updates if they changed this round
    for (auto&& team : m_teams)
        for (auto&& battlePet : team->BattlePets)
            UpdateStats(battlePet->GetGlobalIndex());

    RemoveExpiredAuras();

    // must be incremented before sending round result
    for (auto&& team : m_teams)
        team->ActiveAbility.TurnsPassed++;

    // send round result to players
    SendRoundResults();

    // prepare for next turn
    for (auto&& team : m_teams)
        team->TurnFinished();

    for (auto&& team : m_teams)
    {
        if (!team->HasLivingPet())
        {
            EndBattle(team);
            return;
        }
    }

    ReplaceDeadPets();
}

// Sends in the next pet of every team that lost its front pet. This happens between two rounds, so it doesn't cost a turn.
void PetBattle::ReplaceDeadPets(bool replaced)
{
    bool swapped;
    do
    {
        swapped = false;
        for (auto&& team : m_teams)
        {
            // a trap on the ground can kill the new pet too
            if (!team->HasLivingPet())
            {
                if (replaced)
                    SendRoundResults();
                EndBattle(team);
                return;
            }

            if (team->GetActivePet()->IsAlive())
                continue;

            BattlePetStore avaliablePets;
            team->GetAvaliablePets(avaliablePets);

            // a player with more than one pet left has to choose
            if (team->IsControlledByPlayer() && avaliablePets.size() > 1)
                continue;

            swapped |= SwapActivePet(Trinity::Containers::SelectRandomContainerElement(avaliablePets));
            replaced |= swapped;
        }
    }
    while (swapped);

    RemoveExpiredAuras();

    // the replacements made so far are sent together with the choice of the player
    if (HasDeadFrontPet())
    {
        m_state = PetBattleState::WaitingForReplacements;
        return;
    }

    if (replaced)
        SendRoundResults();

    ContinueBattle();
}

// a player has chosen the pet that replaces the dead front pet
void PetBattle::ReplaceDeadPet(PetBattleTeam* team, BattlePet* battlePet)
{
    if (m_state != PetBattleState::WaitingForReplacements || team->GetActivePet()->IsAlive())
        return;

    if (!team->IsValidBattlePet(battlePet) || !team->CanSwap(battlePet))
        return;

    SwapActivePet(battlePet);
    SendRoundResults();
    ReplaceDeadPets();
}

uint16 PetBattle::GetRemainingRoundTime() const
{
    if (GetType() == PET_BATTLE_TYPE_PVE || m_timer >= PET_BATTLE_PVP_ROUND_TIME)
        return 0;

    return (PET_BATTLE_PVP_ROUND_TIME - m_timer) / IN_MILLISECONDS;
}

// nobody has to wait forever for another player, the battle goes on without a decision
void PetBattle::HandleRoundTimeout()
{
    // the last replacement already starts the next round
    PetBattleState const state = m_state;
    for (auto&& team : m_teams)
    {
        switch (state)
        {
            case PetBattleState::WaitingForFrontPets:
                if (!team->IsReady())
                    team->SelectFrontPet(team->GetActivePet());
                break;
            case PetBattleState::InProgress:
                if (!team->IsReady())
                    team->SetPendingMove(PET_BATTLE_MOVE_TYPE_SWAP_OR_PASS, 0, nullptr);
                break;
            case PetBattleState::WaitingForReplacements:
            {
                if (team->GetActivePet()->IsAlive())
                    break;

                BattlePetStore avaliablePets;
                team->GetAvaliablePets(avaliablePets);
                if (!avaliablePets.empty())
                    ReplaceDeadPet(team, avaliablePets.front());
                break;
            }
            default:
                break;
        }
    }
}

void PetBattle::Update(uint32 diff)
{
    m_timer += diff;

    if (m_started && GetType() != PET_BATTLE_TYPE_PVE && m_timer >= PET_BATTLE_PVP_ROUND_TIME)
        HandleRoundTimeout();

    switch (m_state)
    {
        // Immediatley after battle creation. We must init teams and wait while client chose (or confirm) the front pet
        case PetBattleState::Created:
            if (!PlacePlayers())
            {
                // somebody never arrived
                if (m_timer >= PET_BATTLE_MAX_TELEPORT_TIME)
                    CancelBattle();
                break;
            }

            m_started = true;
            m_timer = 0;
            for (auto&& team : m_teams)
                if (Player* player = team->GetOwner())
                    SendInitialUpdate(player);
            m_state = PetBattleState::WaitingForFrontPets;
            break;
        // Client answered with CMSG_PET_BATTLE_SET_FRONT_PET
        // When both teams are ready we can start with the first round.
        // First round is special. We must send the front pets. PvE pets may perform emotions.
        case PetBattleState::WaitingForFrontPets:
            if (Challenger()->IsReady() && Opponent()->IsReady())
                StartBattle();
            break;
        case PetBattleState::InProgress:
            if (Challenger()->IsReady() && Opponent()->IsReady())
                HandleRound();
            break;
        // Client answers with CMSG_PET_BATTLE_SET_FRONT_PET
        case PetBattleState::WaitingForReplacements:
            break;
        case PetBattleState::Interrupted:
            EndBattle(nullptr);
            break;
        case PetBattleState::Finished:
            break;
        default:
            std::abort();
            break;
    }
}

// The front pet of a team uses its ability. A proc type only casts the turns of the ability with this trigger.
void PetBattle::UseAbility(PetBattleTeam* team, BattlePetAbilityInfo const* ability, int8 procType)
{
    int8 caster = team->GetActivePet()->GetGlobalIndex();
    if (procType != PET_BATTLE_ABILITY_PROC_ON_NONE)
    {
        Cast(caster, ability, 0, procType, true);
        return;
    }

    // the slower pet doesn't get its turn after a death
    if (!m_deadPets.empty())
        return;

    Cast(caster, ability, team->ActiveAbility.TurnsPassed, procType);
    CastAuraProcs(PET_BATTLE_ABILITY_PROC_ON_ABILITY, caster, { caster });
}

// Triggered abilities can't trigger others and don't start a cooldown. The aura target is the holder of the aura the ability belongs to.
bool PetBattle::Cast(int8 caster, BattlePetAbilityInfo const* ability, uint8 turn, int8 procType, bool triggered, uint16 sourceAura, int8 auraTarget)
{
    auto battlePet = GetPet(caster);
    if (!battlePet || !ability)
        return false;

    PetBattleCast cast;
    cast.Ability = ability;
    cast.Caster = caster;
    cast.AuraTarget = auraTarget;
    cast.SourceAura = sourceAura;
    cast.Triggered = triggered || (ability->Entry->Flags & BATTLE_PET_ABILITY_FLAG_NO_PROCS);

    // turns with a trigger have no duration
    for (auto&& turnInfo : ability->Turns)
        if (turnInfo.Entry->Duration == turn && (turn || turnInfo.Entry->ProcType == procType))
            ExecuteTurn(cast, turnInfo);

    // update ability cooldown
    if (!triggered && ability->Entry->Cooldown)
        for (auto&& petAbility : battlePet->Abilities)
            if (petAbility && petAbility->AbilityId == ability->Entry->Id)
                petAbility->Cooldown = ability->Entry->Cooldown;

    return true;
}

void PetBattle::ExecuteTurn(PetBattleCast& cast, BattlePetAbilityTurnInfo const& turn)
{
    for (auto&& effectEntry : turn.Effects)
        if (!BattlePetAbilityEffect(this, cast, effectEntry).Execute())
            break;
}

void PetBattle::TriggerAbility(int8 source, int8 target, uint32 abilityId, uint32 abilityEffect, uint16 sourceAura)
{
    PetBattleEffect effect = CreateEffect(PET_BATTLE_EFFECT_TRIGGER_ABILITY, source, PET_BATTLE_EFFECT_FLAG_NONE, abilityEffect, sourceAura);
    effect.UpdateTriggeredAbility(target, abilityId);
    m_effects.push_back(effect);

    EnterStack();
    Cast(target, GetBattlePetAbilityInfo(abilityId), 1, PET_BATTLE_ABILITY_PROC_ON_NONE, false, sourceAura);
    LeaveStack();
}

// abilities and auras that react to an attack
void PetBattle::CastDamageProcs(PetBattleCast const& cast, int8 target)
{
    // auras that are applied by a proc join the end of the list
    for (auto&& aura : m_auras)
    {
        if (aura->HasExpired() || aura->GetAbilityInfo() == cast.Ability)
            continue;

        if (aura->GetTarget() == cast.Caster || aura->GetTarget() == PET_BATTLE_OBJECT_WEATHER)
            Cast(cast.Caster, aura->GetAbilityInfo(), 0, PET_BATTLE_ABILITY_PROC_ON_DAMAGE_DEALT, true, aura->GetId(), aura->GetTarget());
        else if (aura->GetTarget() == target)
            Cast(target, aura->GetAbilityInfo(), 0, PET_BATTLE_ABILITY_PROC_ON_DAMAGE_TAKEN, true, aura->GetId(), aura->GetTarget());
    }

    Cast(cast.Caster, cast.Ability, 0, PET_BATTLE_ABILITY_PROC_ON_DAMAGE_DEALT, true, cast.SourceAura);
}

// a pet triggers the auras that lie on the given objects
void PetBattle::CastAuraProcs(int8 procType, int8 pet, std::initializer_list<int8> objects)
{
    for (int8 object : objects)
        for (auto&& aura : m_auras)
            if (!aura->HasExpired() && aura->GetTarget() == object && aura->GetAbilityInfo()->HasProc(procType))
                Cast(pet, aura->GetAbilityInfo(), 0, procType, true, aura->GetId(), aura->GetTarget());
}

void PetBattle::ProcessAuras(PetBattleTeamIndex casterTeam)
{
    for (auto&& aura : m_auras)
        if (!aura->HasExpired() && GetTeamOfObject(aura->GetCaster()) == casterTeam)
            aura->Process();
}

void PetBattle::CastRoundEndProcs()
{
    // Damned gives a pet that died in this round one more, which starts now
    for (auto&& aura : m_auras)
        if (!aura->HasExpired() && aura->GetAbility() == BATTLE_PET_ABILITY_UNDEAD && aura->GetTurn() == 1)
            aura->Process();

    // some auras also work for dead pets
    for (int8 pet = PET_BATTLE_OBJECT_FIRST_PET; pet < PET_BATTLE_OBJECT_MAX_PETS; ++pet)
    {
        auto battlePet = GetPet(pet);
        if (!battlePet)
            continue;

        CastAuraProcs(PET_BATTLE_ABILITY_PROC_ON_ROUND_END, pet, { pet });
        if (!battlePet->IsAlive())
            RemoveAllAuras(pet);
    }

    m_turnLevels.back().Turn += 3;

    // Humanoid (238): heals at the end of the round if it dealt damage
    for (int8 pet = PET_BATTLE_OBJECT_FIRST_PET; pet < PET_BATTLE_OBJECT_MAX_PETS; ++pet)
    {
        auto battlePet = GetPet(pet);
        if (battlePet && battlePet->IsAlive() && GetState(pet, BATTLE_PET_STATE_PASSIVE_HUMANOID) && GetState(pet, BATTLE_PET_STATE_CONDITION_DID_DAMAGE_THIS_ROUND))
            TriggerAbility(pet, pet, BATTLE_PET_ABILITY_RECOVERY, 0, 0);
    }

    // Dragonkin (245): deals more damage in the round after it brought its enemy below half health
    if (HasDeadFrontPet())
        return;

    for (auto&& team : m_teams)
    {
        int8 pet = team->GetActivePet()->GetGlobalIndex();
        auto enemy = m_teams[!team->GetTeamIndex()]->GetActivePet();
        if (!GetState(pet, BATTLE_PET_STATE_PASSIVE_DRAGON) || enemy->GetCurrentHealth() * 100.0f / enemy->GetMaxHealth() >= 50.0f)
            continue;

        AddAura(pet, pet, BATTLE_PET_ABILITY_DRAGONKIN, 1, 1, 0);
        SetOwnState(pet, BATTLE_PET_STATE_PASSIVE_DRAGON, 0);
        SendState(pet, pet, BATTLE_PET_STATE_PASSIVE_DRAGON, PET_BATTLE_EFFECT_FLAG_NONE, 0, 0);
    }
}

// Returns true if there is another front pet now. The source is only set if an ability causes the swap.
bool PetBattle::SwapActivePet(BattlePet* battlePet, int8 source, uint32 abilityEffect)
{
    auto team = m_teams[battlePet->GetTeamIndex()];
    auto previousPet = team->GetActivePet();

    // swapping to the pet that is already in front passes the turn
    bool passTurn = battlePet == previousPet;
    if (!passTurn && (!team->IsValidBattlePet(battlePet) || !team->CanSwap(battlePet)))
        return false;

    // an ability that lasts multiple turns can't be cancelled by passing
    if (passTurn && team->HasMultipleTurnAbility())
        return false;

    int8 oldIndex = previousPet->GetGlobalIndex();
    int8 newIndex = battlePet->GetGlobalIndex();

    if (!passTurn)
        CastAuraProcs(PET_BATTLE_ABILITY_PROC_ON_SWAP_OUT, oldIndex, { oldIndex });

    // update team information
    team->ResetActiveAbility();
    team->SetActivePet(battlePet);

    // alert client of active pet swap
    PetBattleEffect effect{ PET_BATTLE_EFFECT_ACTIVE_PET, oldIndex, passTurn ? PET_BATTLE_EFFECT_FLAG_SKIP_TURN : PET_BATTLE_EFFECT_FLAG_NONE, abilityEffect };
    if (source != PET_BATTLE_OBJECT_NONE)
    {
        AdvanceTurn(source);
        effect.SetTurn(m_turnLevels.back().Turn, m_turnLevels.size());
    }
    effect.SetActivePet(newIndex);
    m_effects.push_back(effect);

    // things that wait on the ground for the next pet
    if (!passTurn)
        CastAuraProcs(PET_BATTLE_ABILITY_PROC_ON_SWAP_IN, newIndex, { int8(PET_BATTLE_OBJECT_CHALLENGER_SIDE + team->GetTeamIndex()), PET_BATTLE_OBJECT_WEATHER, newIndex });

    return !passTurn;
}

// Returns false if the pet is already dead. The health isn't changed, some abilities only make a pet count as dead.
bool PetBattle::KillPet(int8 killer, int8 victim, uint32 abilityEffect, uint16 sourceAura)
{
    auto battlePet = GetPet(victim);
    if (!battlePet || !battlePet->IsAlive())
        return false;

    auto victimTeam = m_teams[battlePet->GetTeamIndex()];
    if (victimTeam->GetActivePet() == battlePet)
        victimTeam->ResetActiveAbility();

    // it counts as dead from now on, effects that follow from the removed auras can't hit it anymore
    SetOwnState(victim, BATTLE_PET_STATE_IS_DEAD, 1);

    // auras that do something at the end of the round stay until then, they can bring the pet back
    for (auto&& aura : m_auras)
        if (!aura->HasExpired() && aura->GetTarget() == victim && !(aura->GetCaster() == victim && aura->GetAbilityInfo()->HasProc(PET_BATTLE_ABILITY_PROC_ON_ROUND_END)))
            aura->Remove(0, killer);

    SendState(killer, victim, BATTLE_PET_STATE_IS_DEAD, PET_BATTLE_EFFECT_FLAG_NONE, abilityEffect, sourceAura);

    if (std::find(m_deadPets.begin(), m_deadPets.end(), victim) == m_deadPets.end())
        m_deadPets.push_back(victim);

    return true;
}

void PetBattle::RevivePet(int8 source, int8 target, uint32 abilityEffect, uint16 sourceAura)
{
    SetOwnState(target, BATTLE_PET_STATE_IS_DEAD, 0);
    SetOwnState(target, BATTLE_PET_STATE_HAS_CORPSE, 0);
    SendState(source, target, BATTLE_PET_STATE_IS_DEAD, PET_BATTLE_EFFECT_FLAG_NONE, abilityEffect, sourceAura);

    m_deadPets.erase(std::remove(m_deadPets.begin(), m_deadPets.end(), target), m_deadPets.end());
}

void PetBattle::Catch(int8 source, int8 target, uint32 abilityEffect)
{
    KillPet(source, target, abilityEffect, 0);

    // nothing can bring a caught pet back into the battle
    RemoveAllAuras(target);
    m_cagedPet = GetPet(target);
}

// makes the ability that the front pet uses in this round unusable for some time
bool PetBattle::LockActiveAbility(int8 target, int32 rounds)
{
    auto battlePet = GetPet(target);
    if (!battlePet)
        return false;

    uint32 activeAbility = m_teams[battlePet->GetTeamIndex()]->ActiveAbility.AbilityId;
    for (auto&& ability : battlePet->Abilities)
    {
        if (ability && ability->AbilityId == activeAbility)
        {
            ability->Cooldown = rounds;
            return true;
        }
    }

    return false;
}

// -------------------------------------------------------------------------------

BattlePet* PetBattle::GetPet(int8 index) const
{
    if (index < PET_BATTLE_OBJECT_FIRST_PET || index >= PET_BATTLE_OBJECT_MAX_PETS)
        return nullptr;

    auto team = m_teams[index / PET_BATTLE_MAX_TEAM_PETS];
    size_t localIndex = index % PET_BATTLE_MAX_TEAM_PETS;
    return team && localIndex < team->BattlePets.size() ? team->BattlePets[localIndex] : nullptr;
}

// only for pets and the ground of a team, the weather belongs to nobody
PetBattleTeamIndex PetBattle::GetTeamOfObject(int8 object)
{
    if (object < PET_BATTLE_OBJECT_MAX_PETS)
        return object < PET_BATTLE_MAX_TEAM_PETS ? PET_BATTLE_TEAM_CHALLANGER : PET_BATTLE_TEAM_OPPONENT;

    return object == PET_BATTLE_OBJECT_OPPONENT_SIDE ? PET_BATTLE_TEAM_OPPONENT : PET_BATTLE_TEAM_CHALLANGER;
}

int32 PetBattle::GetOwnState(int8 object, uint32 state) const
{
    if (state >= BATTLE_PET_MAX_STATES || object < PET_BATTLE_OBJECT_FIRST_PET || object >= PET_BATTLE_OBJECT_MAX)
        return 0;

    if (object >= PET_BATTLE_OBJECT_MAX_PETS)
        return m_fieldStates[object - PET_BATTLE_OBJECT_MAX_PETS][state];

    auto battlePet = GetPet(object);
    return battlePet ? battlePet->States[state] : 0;
}

int32 PetBattle::GetState(int8 object, uint32 state) const
{
    int32 value = GetOwnState(object, state);
    if (object < PET_BATTLE_OBJECT_MAX_PETS)
        value += GetOwnState(PET_BATTLE_OBJECT_CHALLENGER_SIDE + GetTeamOfObject(object), state);
    if (object != PET_BATTLE_OBJECT_WEATHER)
        value += GetOwnState(PET_BATTLE_OBJECT_WEATHER, state);

    return value;
}

void PetBattle::SetOwnState(int8 object, uint32 state, int32 value)
{
    if (state >= BATTLE_PET_MAX_STATES || object < PET_BATTLE_OBJECT_FIRST_PET || object >= PET_BATTLE_OBJECT_MAX)
        return;

    if (object >= PET_BATTLE_OBJECT_MAX_PETS)
        m_fieldStates[object - PET_BATTLE_OBJECT_MAX_PETS][state] = value;
    else if (auto battlePet = GetPet(object))
        battlePet->States[state] = value;
}

// -------------------------------------------------------------------------------

void PetBattle::AddAura(int8 caster, int8 target, uint32 abilityId, int32 duration, uint8 maxAllowed, uint32 abilityEffect, uint32 flags, uint16 sourceAura)
{
    auto abilityInfo = GetBattlePetAbilityInfo(abilityId);
    if (!abilityInfo)
        return;

    // an aura starts again if the target can't have another one
    uint8 count = 0;
    for (auto&& aura : m_auras)
    {
        if (aura->HasExpired() || aura->GetTarget() != target || aura->GetAbilityInfo() != abilityInfo)
            continue;

        if (++count >= maxAllowed)
        {
            aura->Refresh(duration, flags);
            return;
        }
    }

    uint16 id = m_lastAuraId + 1;

    // notify client of aura update
    if (!(abilityInfo->Entry->Flags & BATTLE_PET_ABILITY_FLAG_HIDDEN))
    {
        PetBattleEffect effect = CreateEffect(PET_BATTLE_EFFECT_AURA_APPLY, caster, flags, abilityEffect, sourceAura);
        effect.UpdateAura(target, id, abilityId, duration, 0);
        m_effects.push_back(effect);
    }

    // the client also shows an aura that missed or was blocked
    if (flags & PET_BATTLE_EFFECT_FAIL_MASK)
        return;

    m_lastAuraId = id;
    m_auras.emplace_back(new BattlePetAura(this, id, abilityInfo, caster, target, duration, abilityEffect, sourceAura));
    m_auras.back()->OnApply();
}

void PetBattle::RemoveAura(BattlePetAura* aura, uint32 abilityEffect, int8 source)
{
    aura->Remove(abilityEffect, source);
}

// passive abilities can't be removed this way
void PetBattle::RemoveAllAuras(int8 target, uint32 exceptAbility)
{
    for (auto&& aura : m_auras)
        if (!aura->HasExpired() && aura->GetTarget() == target && aura->GetAbility() != exceptAbility && !(aura->GetAbilityInfo()->Entry->Flags & BATTLE_PET_ABILITY_FLAG_HIDDEN))
            aura->Remove(0, PET_BATTLE_OBJECT_NONE);
}

void PetBattle::RemoveAurasWithState(int8 target, uint32 state, uint32 abilityEffect)
{
    for (auto&& aura : m_auras)
    {
        if (aura->HasExpired() || aura->GetTarget() != target)
            continue;

        auto& states = aura->GetAbilityInfo()->States;
        if (std::any_of(states.begin(), states.end(), [state](BattlePetAbilityStateEntry const* stateEntry) { return stateEntry->StateId == state; }))
            aura->Remove(abilityEffect, PET_BATTLE_OBJECT_NONE);
    }
}

void PetBattle::RefreshAuras(int8 target, uint32 abilityId, int32 duration)
{
    for (auto&& aura : m_auras)
        if (!aura->HasExpired() && aura->GetTarget() == target && aura->GetAbility() == abilityId)
            aura->Refresh(duration, PET_BATTLE_EFFECT_FLAG_NONE);
}

// auras are only deleted when no ability is running anymore
void PetBattle::RemoveExpiredAuras()
{
    m_auras.remove_if([](std::unique_ptr<BattlePetAura> const& aura) { return aura->HasExpired(); });
}

BattlePetAura* PetBattle::GetAura(int8 target, uint32 abilityId) const
{
    for (auto&& aura : m_auras)
        if (!aura->HasExpired() && aura->GetTarget() == target && aura->GetAbility() == abilityId)
            return aura.get();

    return nullptr;
}

BattlePetAura* PetBattle::GetAuraById(uint32 id) const
{
    for (auto&& aura : m_auras)
        if (!aura->HasExpired() && aura->GetId() == id)
            return aura.get();

    return nullptr;
}

BattlePetAura* PetBattle::GetBlockingAura(int8 target) const
{
    for (auto&& aura : m_auras)
        if (!aura->HasExpired() && aura->GetTarget() == target && aura->GetCharges() > 0)
            return aura.get();

    return nullptr;
}

// -------------------------------------------------------------------------------

// tells the client if the speed or the maximum health of a pet changed
void PetBattle::UpdateStats(int8 pet, uint32 abilityEffect, uint16 sourceAura)
{
    auto battlePet = GetPet(pet);
    if (!battlePet)
        return;

    PetStats& stats = m_petStats[pet];
    if (stats.Speed != battlePet->GetSpeed())
    {
        stats.Speed = battlePet->GetSpeed();

        PetBattleEffect effect = CreateEffect(PET_BATTLE_EFFECT_SET_SPEED, pet, PET_BATTLE_EFFECT_FLAG_NONE, abilityEffect, sourceAura);
        effect.UpdateStat(pet, stats.Speed);
        m_effects.push_back(effect);
    }

    if (stats.MaxHealth != battlePet->GetMaxHealth())
    {
        SendMaxHealth(pet, pet, abilityEffect, sourceAura);
        if (battlePet->GetCurrentHealth() > battlePet->GetMaxHealth())
        {
            battlePet->SetCurrentHealth(battlePet->GetMaxHealth());
            SendHealth(pet, pet, PET_BATTLE_EFFECT_FLAG_NONE, abilityEffect, sourceAura);
        }
    }
}

// the maximum health of every pet that is affected by the object changed
void PetBattle::UpdateMaxHealth(int8 source, int8 object, uint32 abilityEffect, uint16 sourceAura)
{
    for (int8 pet = PET_BATTLE_OBJECT_FIRST_PET; pet < PET_BATTLE_OBJECT_MAX_PETS; ++pet)
    {
        auto battlePet = GetPet(pet);
        if (!battlePet)
            continue;

        if (object != pet && object != PET_BATTLE_OBJECT_WEATHER && object != PET_BATTLE_OBJECT_CHALLENGER_SIDE + GetTeamOfObject(pet))
            continue;

        SendMaxHealth(source, pet, abilityEffect, sourceAura);

        // the current health can't stay above it
        if (battlePet->GetCurrentHealth() > battlePet->GetMaxHealth())
            battlePet->SetCurrentHealth(battlePet->GetMaxHealth());

        SendHealth(source, pet, PET_BATTLE_EFFECT_FLAG_NONE, abilityEffect, sourceAura);
    }
}

void PetBattle::EnterStack()
{
    TurnLevel level = m_turnLevels.back();
    m_turnLevels.push_back(level);
}

void PetBattle::LeaveStack()
{
    m_turnLevels.pop_back();
}

void PetBattle::ResetTurns()
{
    m_turnLevels.assign(1, TurnLevel());
}

void PetBattle::AdvanceTurn(int8 source)
{
    TurnLevel& level = m_turnLevels.back();
    if (level.Source == source)
        return;

    ++level.Turn;
    level.Source = source;
}

PetBattleEffect PetBattle::CreateEffect(PetBattleEffectType type, int8 source, uint32 flags, uint32 abilityEffect, uint16 sourceAura)
{
    AdvanceTurn(source);

    PetBattleEffect effect{ type, source, flags, abilityEffect };
    effect.SetTurn(m_turnLevels.back().Turn, m_turnLevels.size());
    effect.SetSourceAura(sourceAura);
    return effect;
}

void PetBattle::SendHealth(int8 source, int8 target, uint32 flags, uint32 abilityEffect, uint16 sourceAura)
{
    PetBattleEffect effect = CreateEffect(PET_BATTLE_EFFECT_SET_HEALTH, source, flags, abilityEffect, sourceAura);
    effect.UpdateHealth(target, GetPet(target)->GetCurrentHealth());
    m_effects.push_back(effect);
}

void PetBattle::SendMaxHealth(int8 source, int8 pet, uint32 abilityEffect, uint16 sourceAura)
{
    m_petStats[pet].MaxHealth = GetPet(pet)->GetMaxHealth();

    PetBattleEffect effect = CreateEffect(PET_BATTLE_EFFECT_SET_MAX_HEALTH, source, PET_BATTLE_EFFECT_FLAG_NONE, abilityEffect, sourceAura);
    effect.UpdateStat(pet, m_petStats[pet].MaxHealth);
    m_effects.push_back(effect);
}

void PetBattle::SendState(int8 source, int8 target, uint32 state, uint32 flags, uint32 abilityEffect, uint16 sourceAura)
{
    // these are only used by the server
    switch (state)
    {
        case BATTLE_PET_STATE_START_HEALTH:
        case BATTLE_PET_STATE_START_LEVEL:
        case BATTLE_PET_STATE_STAT_SPEED:
        case BATTLE_PET_STATE_RAMPING_DAMAGE_ID:
        case BATTLE_PET_STATE_RAMPING_DAMAGE_USES:
        case BATTLE_PET_STATE_CONDITION_WAS_DAMAGED_THIS_ROUND:
        case BATTLE_PET_STATE_LAST_HIT_TAKEN:
        case BATTLE_PET_STATE_LAST_HIT_DEALT:
        case BATTLE_PET_STATE_SWAP_OUT_LOCK:
        case BATTLE_PET_STATE_IS_OBJECT:
        case BATTLE_PET_STATE_BLOCKED_ATTACKS:
        case BATTLE_PET_STATE_MOD_PET_TYPE_DAMAGE_DEALT_PCT:
        case BATTLE_PET_STATE_MOD_PET_TYPE_ID:
        case BATTLE_PET_STATE_INTERNAL_CAPTURE_BOOST:
        case BATTLE_PET_STATE_INTERNAL_EFFECT_SUCCEEDED:
        case BATTLE_PET_STATE_HAS_CORPSE:
        case BATTLE_PET_STATE_BLOCKS_OWN_ATTACKS:
        case BATTLE_PET_STATE_CONDITION_DID_DAMAGE_THIS_ROUND:
        case BATTLE_PET_STATE_LAST_HEALTH_BEFORE_DEATH:
            return;
        default:
            break;
    }

    if (!sBattlePetStateStore.LookupEntry(state))
        return;

    PetBattleEffect effect = CreateEffect(PET_BATTLE_EFFECT_SET_STATE, source, flags, abilityEffect, sourceAura);
    effect.UpdateState(target, state, GetOwnState(target, state));
    m_effects.push_back(effect);
}

void PetBattle::SendCatch(int8 source, int8 target, bool caught, uint32 abilityEffect, uint16 sourceAura)
{
    PetBattleEffect effect = CreateEffect(PET_BATTLE_EFFECT_CATCH, source, caught ? PET_BATTLE_EFFECT_FLAG_NONE : PET_BATTLE_EFFECT_FLAG_MISS, abilityEffect, sourceAura);
    effect.UpdateStat(target, caught ? 1 : 0);
    m_effects.push_back(effect);
}

PetBattleTeamIndex PetBattle::GetFirstAttackingTeam()
{
    auto challangerPet = Challenger()->GetActivePet();
    auto opponentPet   = Opponent()->GetActivePet();

    // return random team if active pet speed is the same
    if (challangerPet->GetSpeed() == opponentPet->GetSpeed())
        return roll_chance_i(50) ? PET_BATTLE_TEAM_CHALLANGER : PET_BATTLE_TEAM_OPPONENT;

    return challangerPet->GetSpeed() < opponentPet->GetSpeed() ? PET_BATTLE_TEAM_OPPONENT : PET_BATTLE_TEAM_CHALLANGER;
}

PetBattleTeam* PetBattle::GetTeam(uint64 guid) const
{
    for (auto team : m_teams)
    {
        // wild battle pets and trainers have no owner
        if (team->IsControlledByPlayer() && team->GetOwnerGuid() == guid)
            return team;
    }

    return nullptr;
}

PetBattleTeam* PetBattle::GetTeam(PetBattleTeamIndex team) const
{
    ASSERT(team < PET_BATTLE_MAX_TEAMS);
    return m_teams[team];
}

void PetBattle::SendFinalizeLocation(Player* player)
{
    PetBattleRequest const& request = m_request;

    WorldPacket data(SMSG_PET_BATTLE_FINALIZE_LOCATION, 100);
    data << request.BattleOrigin.x << request.BattleOrigin.y;
    for (uint8 i = 0; i < PET_BATTLE_MAX_TEAMS; i++)
        data << request.TeamPositions[i].y << request.TeamPositions[i].x << request.TeamPositions[i].z;
    data << request.BattleOrigin.z;

    data.WriteBit(!request.BattleFacing);
    data.WriteBit(!request.LocationResult);

    if (request.LocationResult)
        data << uint32(request.LocationResult);
    if (request.BattleFacing)
        data << float(request.BattleFacing);

    player->SendDirectMessage(&data);
}

void PetBattle::SendInitialUpdate(Player * player)
{
    bool hasWatingForFrontPetsMaxSecs = true;
    bool hasPvPMaxRoundTime = true;
    bool hasForfietPenalty = true;
    // the client needs these to show the trainer during the battle
    bool hasCreatureId = IsTrainerBattle();
    bool hasDisplayId = IsTrainerBattle();

    // wild battle pet or trainer, empty in PvP
    ObjectGuid wildBattlePetGuid = Opponent()->GetCreatureGuid();

    // trainers are shown as the owner of their pets, wild battle pets have none
    auto getCharacterGuid = [](PetBattleTeam* team) -> ObjectGuid
    {
        if (team->IsTrainer())
            return team->GetCreatureGuid();
        return ObjectGuid(team->GetOwnerGuid());
    };

    WorldPacket data(SMSG_PET_BATTLE_INITIAL_UPDATE, 1000);

    // enviroment update (bits)
    for (uint8 i = 0; i < 3; i++)
    {
        data.WriteBits(0, 21);                      // AuraCount
        data.WriteBits(0, 21);                      // StateCount
    }

    for (auto&& team : m_teams)
    {
        bool hasRoundTimeSec = GetType() != PET_BATTLE_TYPE_PVE;
        bool hasFrontPet = team->GetActivePet() != nullptr;
        bool trapStatus = true;

        ObjectGuid characterGuid = getCharacterGuid(team);

        data.WriteBit(!trapStatus);
        data.WriteBits(team->BattlePets.size(), 2);
        data.WriteBit(characterGuid[2]);

        for (auto&& pet : team->BattlePets)
        {
            ObjectGuid petEntry = pet->GetId();

            data.WriteBits(0, 21);      // aura count
            data.WriteBit(petEntry[3]);
            data.WriteBits(0, 21);

            //

            uint8 abilityCount = 0;
            for (uint8 i = 0; i < BATTLE_PET_MAX_ABILITIES; i++)
                if (pet->Abilities[i])
                    abilityCount++;

            data.WriteBit(petEntry[0]);
            data.WriteBit(!pet->GetFlags());
            data.WriteBit(petEntry[5]);
            data.WriteBit(petEntry[1]);

            data.WriteBits(abilityCount, 20);
            data.WriteBit(0);
            data.WriteBits(pet->GetNickname().size(), 7);
            data.WriteBit(petEntry[2]);
            data.WriteBit(petEntry[4]);

            for (uint8 i = 0; i < BATTLE_PET_MAX_ABILITIES; i++)
                if (pet->Abilities[i])
                    data.WriteBit(0);

            data.WriteBit(petEntry[6]);
            data.WriteBit(petEntry[7]);
        }

        data.WriteBit(!hasFrontPet);
        data.WriteBit(!hasRoundTimeSec);
        data.WriteBit(characterGuid[5]);
        data.WriteBit(characterGuid[3]);
        data.WriteBit(characterGuid[4]);
        data.WriteBit(characterGuid[6]);
        data.WriteBit(characterGuid[7]);
        data.WriteBit(characterGuid[0]);
        data.WriteBit(characterGuid[1]);
    }

    data.WriteBit(!hasForfietPenalty);

    data.WriteBit(GetType() != PET_BATTLE_TYPE_PVP_DUEL);   // CanAwardXP
    data.WriteBit(GetType() != PET_BATTLE_TYPE_PVE);        // IsPvP

    data.WriteBit(!hasDisplayId);
    data.WriteBit(!hasCreatureId);
    data.WriteBit(!hasWatingForFrontPetsMaxSecs);
    data.WriteBit(!wildBattlePetGuid);

    data.WriteBit(wildBattlePetGuid[2]);
    data.WriteBit(wildBattlePetGuid[4]);
    data.WriteBit(wildBattlePetGuid[5]);
    data.WriteBit(wildBattlePetGuid[1]);
    data.WriteBit(wildBattlePetGuid[3]);
    data.WriteBit(wildBattlePetGuid[6]);
    data.WriteBit(wildBattlePetGuid[7]);
    data.WriteBit(wildBattlePetGuid[0]);

    data.WriteBit(!hasPvPMaxRoundTime);
    data.WriteBit(0); // CurPetBattleState

    for (auto&& team : m_teams)
    {
        ObjectGuid characterGuid = getCharacterGuid(team);

        bool hasRoundTimeSec = GetType() != PET_BATTLE_TYPE_PVE;
        bool hasFrontPet = team->GetActivePet() != nullptr;
        bool trapStatus = true;

        uint8 battlePetTeamIndex = 0;
        for (auto&& pet : team->BattlePets)
        {
            data << battlePetTeamIndex;
            battlePetTeamIndex++;
            ObjectGuid petEntry = pet->GetId();

            for (uint8 i = 0; i < BATTLE_PET_MAX_ABILITIES; i++)
            {
                if (!pet->Abilities[i])
                    continue;

                data << uint32(pet->Abilities[i]->AbilityId);
                data << uint8(i);
                if (true)
                    data << uint8(pet->GetGlobalIndex());
                data << uint16(std::max<int16>(pet->Abilities[i]->Cooldown, 0));
                data << uint16(pet->Abilities[i]->Lockdown);
            }

            data << uint32(0);
            data.WriteByteSeq(petEntry[4]);
            data << uint16(pet->GetLevel());
            data.WriteByteSeq(petEntry[7]);
            data << uint16(pet->GetQuality());
            data.WriteByteSeq(petEntry[6]);
            data << uint32(pet->GetPower());
            data.WriteByteSeq(petEntry[0]);
            data << uint32(pet->GetMaxHealth());
            data.WriteByteSeq(petEntry[5]);
            data.WriteByteSeq(petEntry[2]);
            data << uint32(pet->GetSpeed());
            data << uint32(pet->GetCurrentHealth());
            data.WriteByteSeq(petEntry[3]);
            data << uint32(pet->GetDisplayId());
            data.WriteByteSeq(petEntry[1]);
            data << uint32(0);
            data << uint16(pet->GetXp());
            if (uint16 flags = pet->GetFlags())
                data << flags;
            data.WriteString(pet->GetNickname());
            data << uint32(pet->GetSpecies());
        }

        if (trapStatus)
            data << uint32(team->GetTrapStatus());

        data << uint32(team->GetOwner() ? team->GetOwner()->GetBattlePetMgr().GetTrapAbility() : 0);
        data.WriteByteSeq(characterGuid[5]);
        data.WriteByteSeq(characterGuid[7]);
        data.WriteByteSeq(characterGuid[6]);
        data.WriteByteSeq(characterGuid[1]);
        data.WriteByteSeq(characterGuid[4]);
        data.WriteByteSeq(characterGuid[0]);

        if (hasFrontPet)
            data << uint8(team->ConvertToLocalIndex(team->GetActivePet()->GetGlobalIndex()));

        // wild battle pets and trainers fight against the first living pet, against other players the first pet can be chosen
        if (GetType() == PET_BATTLE_TYPE_PVE || team->BattlePets.size() < 2)
            data << uint8(PET_BATTLE_TEAM_INPUT_FLAG_LOCK_ABILITY_2 | PET_BATTLE_TEAM_INPUT_FLAG_LOCK_PET_SWAP);
        else
            data << uint8(PET_BATTLE_TEAM_INPUT_FLAG_SELECT_NEW_PET);

        if (hasRoundTimeSec)
            data << uint16(GetRemainingRoundTime());

        data.WriteByteSeq(characterGuid[3]);
        data.WriteByteSeq(characterGuid[2]);
    }

    if (hasForfietPenalty)
        data << uint8(10);

    if (true)
        data << uint8(PET_BATTLE_ROUND_RESULT_INITIALISE);

    data.WriteByteSeq(wildBattlePetGuid[5]);
    data.WriteByteSeq(wildBattlePetGuid[4]);
    data.WriteByteSeq(wildBattlePetGuid[3]);
    data.WriteByteSeq(wildBattlePetGuid[2]);
    data.WriteByteSeq(wildBattlePetGuid[7]);
    data.WriteByteSeq(wildBattlePetGuid[0]);
    data.WriteByteSeq(wildBattlePetGuid[1]);
    data.WriteByteSeq(wildBattlePetGuid[6]);

    if (hasDisplayId)
        data << uint32(Opponent()->GetTrainerDisplayId());

    if (hasPvPMaxRoundTime)
        data << uint16(PET_BATTLE_PVP_ROUND_TIME / IN_MILLISECONDS);

    data << uint32(GetRound());

    if (hasWatingForFrontPetsMaxSecs)
        data << uint16(PET_BATTLE_PVP_ROUND_TIME / IN_MILLISECONDS);

    if (hasCreatureId)
        data << uint32(Opponent()->GetTrainerEntry());

    player->SendDirectMessage(&data);
}

void PetBattle::SendFirstRound(Player* player)
{
    // This packet makes front pets take their positions and client shows "Battle!" message on the screen.
    WorldPacket data(SMSG_PET_BATTLE_FIRST_ROUND, 100);
    for (auto&& team : m_teams)
    {
        data << uint16(GetRemainingRoundTime());    // RoundTimeSecs
        data << uint8(team->GetTrapStatus());
        data << uint8(team->GetInputStatusFlags());
    }

    data << GetRound();

    data.WriteBit(0); // NextPetBattleState
    data.WriteBits(0, 3);
    data.WriteBits(0, 20);
    data.WriteBits(m_effects.size(), 22);

    for (auto&& effect : m_effects)
    {
        data.WriteBit(1);
        data.WriteBit(1);
        data.WriteBit(1);
        data.WriteBit(1);
        data.WriteBit(effect.GetSource() == PET_BATTLE_NULL_PET_INDEX);

        data.WriteBits(effect.Targets.size(), 25);
        for (auto&& target : effect.Targets)
        {
            data.WriteBit(0);
            data.WriteBits(target.Type, 3);
        }

        data.WriteBit(1);
        data.WriteBit(!effect.GetType());
    }

    for (auto&& effect : m_effects)
    {
        if (effect.GetSource() != PET_BATTLE_NULL_PET_INDEX)
            data << uint8(effect.GetSource());

        for (auto&& target : effect.Targets)
        {
            data << uint8(target.Target);
        }

        if (uint8 type = effect.GetType())
            data << uint8(type);
    }

    if (true)
        data << uint8(PET_BATTLE_ROUND_RESULT_NORMAL);

    player->SendDirectMessage(&data);
}

// sends everything that happened since the last result
void PetBattle::SendRoundResults()
{
    for (auto&& team : m_teams)
        if (Player* player = team->GetOwner())
            SendRoundResult(player);

    m_effects.clear();
    m_deadPets.clear();
    ResetTurns();
}

void PetBattle::SendRoundResult(Player* player)
{
    WorldPacket data(SMSG_PET_BATTLE_ROUND_RESULT, 300);

    for (auto&& team : m_teams)
    {
        data << uint8(team->GetTrapStatus());
        data << uint8(team->GetInputStatusFlags());
        data << uint16(GetRemainingRoundTime());    // RoundTimeSecs
    }

    data << uint32(GetRound());
    data.WriteBits(m_effects.size(), 22);

    for (auto&& effect : m_effects)
    {
        data.WriteBit(!effect.GetAbilityEffect());
        data.WriteBit(!effect.GetType());
        data.WriteBits(effect.Targets.size(), 25);
        data.WriteBit(!effect.GetSourceAura());

        for (auto&& target : effect.Targets)
        {
            auto& targetData = target.Data;
            data.WriteBits(target.Type, 3);
            if (target.Type == PET_BATTLE_EFFECT_TARGET_EX_STAT_CHANGE)
                data.WriteBit(!targetData.StatValue);
            if (target.Type == PET_BATTLE_EFFECT_TARGET_EX_AURA)
            {
                data.WriteBit(!targetData.Aura.AuraInstanceId);
                data.WriteBit(!targetData.Aura.RoundsRemaing);
                data.WriteBit(!targetData.Aura.AbilityId);
                data.WriteBit(!targetData.Aura.CurrentRound);
            }
            if (target.Type == PET_BATTLE_EFFECT_TARGET_EX_NPC_EMOTE)
                data.WriteBit(1);
            if (target.Type == PET_BATTLE_EFFECT_TARGET_EX_ABILITY_CHANGE)
            {
                data.WriteBit(1);
                data.WriteBit(1);
                data.WriteBit(1);
            }
            if (target.Type == PET_BATTLE_EFFECT_TARGET_EX_TRIGGER_ABILITY)
                data.WriteBit(!targetData.TriggeredAbility);
            if (target.Type == PET_BATTLE_EFFECT_TARGET_EX_STATE)
            {
                data.WriteBit(!targetData.State.Value);
                data.WriteBit(!targetData.State.StateId);
            }
            data.WriteBit(!(target.Target != PET_BATTLE_NULL_PET_INDEX));
            if (target.Type == PET_BATTLE_EFFECT_TARGET_EX_PET)
                data.WriteBit(!targetData.Health);
        }

        data.WriteBit(effect.GetSource() == PET_BATTLE_NULL_PET_INDEX);
        data.WriteBit(!effect.GetTurn());
        data.WriteBit(!effect.GetStackDepth());
        data.WriteBit(!effect.GetFlags());
    }

    data.WriteBit(!GetRoundResult());
    data.WriteBits(m_deadPets.size(), 3);
    size_t cooldownPos = data.bitwpos();
    data.WriteBits(0, 20);

    struct CooldownInfo
    {
        uint8 Index;
        BattlePetAbility* Ability;
        int8 BattlePetGlobalIndex;
    };

    std::vector<CooldownInfo> cooldowns;
    for (auto&& team : m_teams)
    {
        for (auto&& pet : team->BattlePets)
        {
            for (uint8 i = 0; i < BATTLE_PET_MAX_ABILITIES; i++)
            {
                // also sent once when it reaches 0
                BattlePetAbility* ability = pet->Abilities[i].get();
                if (!ability || ability->Cooldown < 0)
                    continue;

                data.WriteBit(0);
                cooldowns.push_back({ i, ability, pet->GetGlobalIndex() });
            }
        }
    }

    data.FlushBits();
    data.PutBits(cooldownPos, cooldowns.size(), 20);

    for (auto&& it : cooldowns)
    {
        data << uint16(it.Ability->Cooldown);
        data << uint16(it.Ability->Lockdown);
        data << uint32(it.Ability->AbilityId);
        data << uint8(it.Index);
        if (true)
            data << it.BattlePetGlobalIndex;
    }

    for (auto&& effect : m_effects)
    {
        if (uint16 flags = effect.GetFlags())
            data << uint16(flags);

        if (uint16 sourceAura = effect.GetSourceAura())
            data << uint16(sourceAura);

        if (uint32 abilityEffect = effect.GetAbilityEffect())
            data << uint32(abilityEffect);

        for (auto&& target : effect.Targets)
        {
            auto& targetData = target.Data;
            if (target.Target != PET_BATTLE_NULL_PET_INDEX)
                data << uint8(target.Target);
            if (target.Type == PET_BATTLE_EFFECT_TARGET_EX_AURA)
            {
                if (targetData.Aura.AuraInstanceId)
                    data << uint32(targetData.Aura.AuraInstanceId);
                if (targetData.Aura.RoundsRemaing)
                    data << uint32(targetData.Aura.RoundsRemaing);
                if (targetData.Aura.CurrentRound)
                    data << uint32(targetData.Aura.CurrentRound);
                if (targetData.Aura.AbilityId)
                    data << uint32(targetData.Aura.AbilityId);
            }
            if (target.Type == PET_BATTLE_EFFECT_TARGET_EX_STAT_CHANGE && targetData.StatValue)
                data << uint32(targetData.StatValue);
            if (target.Type == PET_BATTLE_EFFECT_TARGET_EX_STATE)
            {
                if (targetData.State.StateId)
                    data << uint32(targetData.State.StateId);
                if (targetData.State.Value)
                    data << uint32(targetData.State.Value);
            }
            if (target.Type == PET_BATTLE_EFFECT_TARGET_EX_ABILITY_CHANGE)
            {
                data << uint32(0);
                data << uint32(0);
                data << uint32(0);
            }
            if (target.Type == PET_BATTLE_EFFECT_TARGET_EX_PET && targetData.Health)
                data << uint32(targetData.Health);
            if (target.Type == PET_BATTLE_EFFECT_TARGET_EX_TRIGGER_ABILITY && targetData.TriggeredAbility)
                data << uint32(targetData.TriggeredAbility);
            if (target.Type == PET_BATTLE_EFFECT_TARGET_EX_NPC_EMOTE)
                data << uint32(0);
        }

        if (uint8 type = effect.GetType())
            data << uint8(type);
        if (uint16 turn = effect.GetTurn())
            data << uint16(turn);
        if (effect.GetSource() != PET_BATTLE_NULL_PET_INDEX)
            data << uint8(effect.GetSource());
        if (uint8 stackDepth = effect.GetStackDepth())
            data << uint8(stackDepth);
    }

    if (uint8 roundResult = GetRoundResult())
        data << uint8(roundResult);

    for (int8 deadPet : m_deadPets)
        data << uint8(deadPet);

    player->SendDirectMessage(&data);
}

void PetBattle::SendFinalRound(Player* player)
{
    WorldPacket data(SMSG_PET_BATTLE_FINAL_ROUND, 100);
    data.WriteBit(GetType() != PET_BATTLE_TYPE_PVE);    // PvpBattle

    for (auto team : m_teams)
        data.WriteBit(GetWinningTeam() == team);

    data.WriteBits(m_teams[0]->BattlePets.size() + m_teams[1]->BattlePets.size(), 20);

    for (auto&& team : m_teams)
    {
        for (auto&& pet : team->BattlePets)
        {
            bool caged = GetCagedPet() == pet;

            data.WriteBit(0); // !has level
            data.WriteBit(caged); // Caged
            data.WriteBit(team->SeenAction.find(pet) != team->SeenAction.end());      // SeenAction
            data.WriteBit(0); // !has xp
            data.WriteBit(caged && GetWinningTeam() != team);                    // Captured
            data.WriteBit(0); // !has old level
            data.WriteBit(pet->HasGainedXP());                                         // AwardedXP
        }
    }

    // Abandoned. If this isn't set the client shows the result and stays in the battle until its CMSG_PET_BATTLE_FINAL_NOTIFY is answered
    data.WriteBit(m_forfeited);

    for (auto&& team : m_teams)
    {
        for (auto&& pet : team->BattlePets)
        {
            data << uint32(pet->GetCurrentHealth());
            if (true)
                data << uint16(pet->GetOldLevel());
            if (true)
                data << uint16(pet->GetXp());
            data << uint8(pet->GetGlobalIndex());
            if (true)
                data << uint16(pet->GetLevel());
            data << uint32(pet->GetMaxHealth());
        }
    }

    for (auto team : m_teams)
        data << uint32(team->GetTrainerEntry());    // NpcCreatureID

    player->SendDirectMessage(&data);
}

void PetBattle::SendFinished(Player* player)
{
    WorldPacket data(SMSG_PET_BATTLE_FINISHED, 0);
    player->SendDirectMessage(&data);
}

// -------------------------------------------------------------------------------

void PetBattleEffect::SetNoTarget()
{
    PetBattleEffectTarget target;
    target.Type = PET_BATTLE_EFFECT_TARGET_EX_NONE;
    target.Target = PET_BATTLE_NULL_PET_INDEX;

    Targets.push_back(target);
}

void PetBattleEffect::SetActivePet(int8 targetPet)
{
    PetBattleEffectTarget target;
    target.Type = PET_BATTLE_EFFECT_TARGET_EX_NONE;
    target.Target = targetPet;

    Targets.push_back(target);
}

void PetBattleEffect::UpdateHealth(int8 targetPet, uint32 health)
{
    PetBattleEffectTarget target;
    target.Type = PET_BATTLE_EFFECT_TARGET_EX_PET;
    target.Target = targetPet;
    target.Data.Health = health;

    Targets.push_back(target);
}

void PetBattleEffect::UpdateState(int8 targetPet, uint32 state, uint32 value)
{
    PetBattleEffectTarget target;
    target.Type = PET_BATTLE_EFFECT_TARGET_EX_STATE;
    target.Target = targetPet;
    target.Data.State.StateId = state;
    target.Data.State.Value = value;

    Targets.push_back(target);
}

void PetBattleEffect::UpdateAura(int8 targetPet, uint32 auraInstance, uint32 ability, int32 duration, uint32 turn)
{
    PetBattleEffectTarget target;
    target.Type = PET_BATTLE_EFFECT_TARGET_EX_AURA;
    target.Target = targetPet;
    target.Data.Aura.AuraInstanceId = auraInstance;
    target.Data.Aura.AbilityId = ability;
    target.Data.Aura.CurrentRound = turn;
    target.Data.Aura.RoundsRemaing = duration;

    Targets.push_back(target);
}

void PetBattleEffect::UpdateStat(int8 targetPet, uint32 value)
{
    PetBattleEffectTarget target;
    target.Type = PET_BATTLE_EFFECT_TARGET_EX_STAT_CHANGE;
    target.Target = targetPet;
    target.Data.StatValue = value;

    Targets.push_back(target);
}

void PetBattleEffect::UpdateTriggeredAbility(int8 targetPet, uint32 ability)
{
    PetBattleEffectTarget target;
    target.Type = PET_BATTLE_EFFECT_TARGET_EX_TRIGGER_ABILITY;
    target.Target = targetPet;
    target.Data.TriggeredAbility = ability;

    Targets.push_back(target);
}

// -------------------------------------------------------------------------------

void PetBattleSystem::Update(uint32 diff)
{
    m_updatePetBattlesTimer += diff;

    // update all pet battles
    if (m_updatePetBattlesTimer >= PET_BATTLE_SYSTEM_UPDATE_BATTLE_TIMER)
    {
        for (auto&& petBattleSet : m_petBattles)
        {
            auto petBattle = petBattleSet.second;
            petBattle->Update(m_updatePetBattlesTimer);
            if (petBattle->GetState() == PetBattleState::Finished)
                m_petBattlesToRemove.insert(petBattle);
        }

        m_updatePetBattlesTimer = 0;

        for (auto& petBattleToRemove : m_petBattlesToRemove)
            Remove(petBattleToRemove);

        m_petBattlesToRemove.clear();

        RemoveExpiredDuelRequests();
        ReturnPlayers();
    }

    m_queueTimer += diff;
    if (m_queueTimer >= PET_BATTLE_QUEUE_UPDATE_TIMER)
    {
        m_queueTimer = 0;
        UpdateQueue();
    }
}

// checks that don't depend on the opponent
PetBattleRequestReason PetBattleSystem::CheckPlayer(Player* player)
{
    if (!player->IsAlive())
        return PET_BATTLE_REQUEST_DEAD;

    if (player->IsInCombat())
        return PET_BATTLE_REQUEST_ALREADY_IN_COMBAT;

    if (player->GetVehicle())
        return PET_BATTLE_REQUEST_SEATED;

    if (player->GetTransport() || player->IsInFlight())
        return PET_BATTLE_REQUEST_NOT_DURING_FLYING;

    if (GetPlayerPetBattle(player->GetGUID()))
        return PET_BATTLE_REQUEST_ALREADY_IN_PETBATTLE;

    return PET_BATTLE_REQUEST_OK;
}

// makes sure there is enough room for the pet battle
PetBattleRequestReason PetBattleSystem::CheckLocation(Player* player, PetBattleRequest& request)
{
    for (uint8 i = 0; i < PET_BATTLE_MAX_TEAMS; i++)
    {
        G3D::Vector3& pos = request.TeamPositions[i];
        G3D::Vector3& origin = request.BattleOrigin;
        if (player->GetMap()->getObjectHitPos(player->GetPhaseMask(), origin.x, origin.y, origin.z, pos.x, pos.y, pos.z, pos.x, pos.y, pos.z, 0.0f))
            return PET_BATTLE_REQUEST_GROUND_NOT_ENOUGHT_SMOOTH;
    }

    return PET_BATTLE_REQUEST_OK;
}

// player needs at least one living battle pet in the loadout slots
PetBattleRequestReason PetBattleSystem::CheckPets(Player* player)
{
    auto &battlePetMgr = player->GetBattlePetMgr();

    bool hasPet = false;
    for (uint8 i = 0; i < BATTLE_PET_MAX_LOADOUT_SLOTS; i++)
    {
        uint64 battlePetId = battlePetMgr.GetLoadoutSlot(i);
        if (!battlePetId)
            continue;

        if (auto battlePet = battlePetMgr.GetBattlePet(battlePetId))
        {
            if (battlePet->IsAlive())
                return PET_BATTLE_REQUEST_OK;

            hasPet = true;
        }
    }

    return hasPet ? PET_BATTLE_REQUEST_PET_ALL_DEAD : PET_BATTLE_REQUEST_NEED_AT_LEAST_1_PET_IN_SLOT;
}

PetBattleRequestReason PetBattleSystem::CheckLocationAndPets(Player* player, PetBattleRequest& request)
{
    PetBattleRequestReason result = CheckLocation(player, request);
    return result == PET_BATTLE_REQUEST_OK ? CheckPets(player) : result;
}

void PetBattleSystem::PreparePlayer(Player* player, Unit* opponent, G3D::Vector3 const& opponentPosition)
{
    player->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED | UNIT_FLAG_IMMUNE_TO_NPC);
    player->SetTarget(opponent->GetGUID());
    player->SetFacingTo(player->GetAngle(opponentPosition.x, opponentPosition.y));
    player->SetControlled(true, UNIT_STATE_ROOT);
}

void PetBattleSystem::StartWildBattle(Player* player, PetBattleRequest& request)
{
    auto fail = [player](PetBattleRequestReason reason)
    {
        TC_LOG_DEBUG("battlepets", "PetBattleSystem::StartWildBattle: %s (%u) can't start a wild pet battle, reason %u",
            player->GetName().c_str(), player->GetGUID().GetCounter(), uint32(reason));
        player->GetSession()->SendPetBattleRequestFailed(reason);
    };

    PetBattleRequestReason result = CheckPlayer(player);
    if (result != PET_BATTLE_REQUEST_OK)
        return fail(result);

    Creature* wildBattlePet = ObjectAccessor::GetCreatureOrPetOrVehicle(*player, request.OpponentGuid);
    if (!wildBattlePet)
        return fail(PET_BATTLE_REQUEST_INVALID_TARGET);

    if (!wildBattlePet->IsWithinDistInMap(player, PETBATTLE_INTERACTION_DIST))
        return fail(PET_BATTLE_REQUEST_TOO_FAR);

    // player must be able to interact with the creature
    if (!player->GetNPCIfCanInteractWith(request.OpponentGuid, UNIT_NPC_FLAG_WILDPET_CAPTURABLE))
        return fail(PET_BATTLE_REQUEST_NOT_VALID_TARGET);

    if (!player->IsWithinLOSInMap(wildBattlePet))
        return fail(PET_BATTLE_REQUEST_AREA_NOT_CLEAR);

    if (!sBattlePetSpawnMgr->GetWildBattlePet(wildBattlePet))
        return fail(PET_BATTLE_REQUEST_INVALID_TARGET);

    result = CheckLocationAndPets(player, request);
    if (result != PET_BATTLE_REQUEST_OK)
        return fail(result);

    PreparePlayer(player, wildBattlePet, request.TeamPositions[PET_BATTLE_TEAM_OPPONENT]);

    // the creature disappears from the world during the battle
    sBattlePetSpawnMgr->EnteredBattle(wildBattlePet);

    request.Type = PET_BATTLE_TYPE_PVE;
    request.Challenger = player;
    request.Opponent = wildBattlePet;

    Create(request);
}

void PetBattleSystem::StartTrainerBattle(Player* player, Creature* trainer)
{
    // the battles are only updated in the world thread, creating one in a map thread isn't safe
    if (std::this_thread::get_id() != sWorld->GetThreadId())
    {
        TC_LOG_ERROR("battlepets", "PetBattleSystem::StartTrainerBattle: battle against trainer %u can only be started by an action of the player", trainer->GetEntry());
        return;
    }

    if (!sWorld->getBoolConfig(CONFIG_PET_BATTLES_ENABLED))
    {
        ChatHandler(player->GetSession()).SendSysMessage("Pet battles are disabled");
        return;
    }

    auto fail = [player, trainer](PetBattleRequestReason reason)
    {
        TC_LOG_DEBUG("battlepets", "PetBattleSystem::StartTrainerBattle: %s (%u) can't start a pet battle against trainer %u, reason %u",
            player->GetName().c_str(), player->GetGUID().GetCounter(), trainer->GetEntry(), uint32(reason));
        player->GetSession()->SendPetBattleRequestFailed(reason);
    };

    PetBattleRequestReason result = CheckPlayer(player);
    if (result != PET_BATTLE_REQUEST_OK)
        return fail(result);

    if (!sObjectMgr->GetPetBattleTrainerTeam(trainer->GetEntry()))
        return fail(PET_BATTLE_REQUEST_NEED_TO_BE_TRAINER);

    // The client only sends a location for wild battles. Here the player's team stands in front of the trainer.
    float const teamDistance = 10.0f;
    float const groundSearchDistance = 50.0f;

    auto getGround = [player, groundSearchDistance](G3D::Vector3 const& pos, float defaultHeight)
    {
        float ground = player->GetMap()->GetHeight(player->GetPhaseMask(), pos.x, pos.y, pos.z + 2.0f, true, groundSearchDistance);
        return ground > INVALID_HEIGHT ? ground : defaultHeight;
    };

    PetBattleRequest request;
    request.OpponentGuid = trainer->GetGUID();
    request.LocationResult = PET_BATTLE_REQUEST_OK;

    G3D::Vector3& playerTeam = request.TeamPositions[PET_BATTLE_TEAM_CHALLANGER];
    playerTeam.x = trainer->GetPositionX() + teamDistance * std::cos(trainer->GetOrientation());
    playerTeam.y = trainer->GetPositionY() + teamDistance * std::sin(trainer->GetOrientation());
    playerTeam.z = player->GetPositionZ();
    playerTeam.z = getGround(playerTeam, playerTeam.z);

    G3D::Vector3& trainerTeam = request.TeamPositions[PET_BATTLE_TEAM_OPPONENT];
    trainerTeam = G3D::Vector3(trainer->GetPositionX(), trainer->GetPositionY(), trainer->GetPositionZ());

    request.BattleOrigin.x = (playerTeam.x + trainerTeam.x) * 0.5f;
    request.BattleOrigin.y = (playerTeam.y + trainerTeam.y) * 0.5f;
    request.BattleOrigin.z = playerTeam.z;
    request.BattleOrigin.z = getGround(request.BattleOrigin, playerTeam.z);

    request.BattleFacing = Position::NormalizeOrientation(std::atan2(trainerTeam.y - playerTeam.y, trainerTeam.x - playerTeam.x));

    result = CheckLocationAndPets(player, request);
    if (result != PET_BATTLE_REQUEST_OK)
        return fail(result);

    PreparePlayer(player, trainer, request.TeamPositions[PET_BATTLE_TEAM_OPPONENT]);

    request.Type = PET_BATTLE_TYPE_PVE;
    request.TrainerBattle = true;
    request.Challenger = player;
    request.Opponent = trainer;

    Create(request);
}

// -------------------------------------------------------------------------------

PetBattleRequestReason PetBattleSystem::CheckDuelOpponent(Player* challenger, Player* opponent)
{
    PetBattleRequestReason result = CheckPlayer(opponent);
    if (result != PET_BATTLE_REQUEST_OK)
        return result;

    if (!challenger->IsWithinDistInMap(opponent, PET_BATTLE_DUEL_DISTANCE))
        return PET_BATTLE_REQUEST_TOO_FAR;

    if (!challenger->IsWithinLOSInMap(opponent))
        return PET_BATTLE_REQUEST_AREA_NOT_CLEAR;

    return PET_BATTLE_REQUEST_OK;
}

// a player challenges another one, the battle starts when the challenge is accepted
void PetBattleSystem::RequestDuel(Player* challenger, PetBattleRequest& request)
{
    auto fail = [challenger](uint32 reason)
    {
        TC_LOG_DEBUG("battlepets", "PetBattleSystem::RequestDuel: %s (%u) can't challenge another player, reason %u",
            challenger->GetName().c_str(), challenger->GetGUID().GetCounter(), reason);
        challenger->GetSession()->SendPetBattleRequestFailed(reason);
    };

    // a new challenge replaces the last one
    auto oldRequest = m_duelRequests.find(challenger->GetGUID());
    if (oldRequest != m_duelRequests.end())
        RemoveDuelRequest(oldRequest);

    PetBattleRequestReason result = CheckPlayer(challenger);
    if (result != PET_BATTLE_REQUEST_OK)
        return fail(result);

    Player* opponent = ObjectAccessor::GetPlayer(*challenger, request.OpponentGuid);
    if (!opponent || opponent == challenger || !challenger->CanSeeOrDetect(opponent))
        return fail(PET_BATTLE_REQUEST_NOT_VALID_TARGET);

    result = CheckDuelOpponent(challenger, opponent);
    if (result != PET_BATTLE_REQUEST_OK)
        return fail(result);

    // the client has already found out that a battle isn't possible here
    if (request.LocationResult != PET_BATTLE_REQUEST_OK)
        return fail(request.LocationResult < PET_BATTLE_REQUEST_OK ? request.LocationResult : uint32(PET_BATTLE_REQUEST_NOT_HERE));

    // both players walk to these positions
    for (uint8 i = 0; i < PET_BATTLE_MAX_TEAMS; i++)
    {
        G3D::Vector3 const& position = request.TeamPositions[i];
        if (!MapManager::IsValidMapCoord(challenger->GetMapId(), position.x, position.y, position.z)
            || !challenger->IsWithinDist3d(position.x, position.y, position.z, 2.0f * PET_BATTLE_DUEL_DISTANCE))
            return fail(PET_BATTLE_REQUEST_NOT_HERE);
    }

    result = CheckLocationAndPets(challenger, request);
    if (result != PET_BATTLE_REQUEST_OK)
        return fail(result);

    PetBattleDuelRequest& duelRequest = m_duelRequests[challenger->GetGUID()];
    duelRequest.Request = request;
    duelRequest.ExpireTime = time(nullptr) + PET_BATTLE_DUEL_REQUEST_TIME;

    opponent->GetSession()->SendPetBattleChallenge(challenger->GetGUID(), request);
}

// The challenged player accepts or declines, or the challenger doesn't want to wait anymore. The guid always is the other player.
void PetBattleSystem::AnswerDuel(Player* player, ObjectGuid guid, bool canceled)
{
    auto itr = m_duelRequests.find(guid);
    if (itr == m_duelRequests.end() || itr->second.Request.OpponentGuid != player->GetGUID())
    {
        itr = m_duelRequests.find(player->GetGUID());
        if (canceled && itr != m_duelRequests.end() && itr->second.Request.OpponentGuid == guid)
            RemoveDuelRequest(itr);
        return;
    }

    PetBattleRequest request = itr->second.Request;
    m_duelRequests.erase(itr);

    Player* challenger = ObjectAccessor::FindPlayer(guid);
    if (canceled)
    {
        if (challenger)
            challenger->GetSession()->SendPetBattleRequestFailed(PET_BATTLE_REQUEST_DECLINED);
        return;
    }

    if (!challenger)
    {
        player->GetSession()->SendPetBattleRequestFailed(PET_BATTLE_REQUEST_NOT_VALID_TARGET);
        return;
    }

    StartDuel(challenger, player, request);
}

void PetBattleSystem::StartDuel(Player* challenger, Player* opponent, PetBattleRequest& request)
{
    // a lot can have happened since the challenge
    PetBattleRequestReason result = CheckPlayer(challenger);
    if (result == PET_BATTLE_REQUEST_OK)
        result = CheckDuelOpponent(challenger, opponent);
    if (result == PET_BATTLE_REQUEST_OK)
        result = CheckLocationAndPets(challenger, request);
    if (result == PET_BATTLE_REQUEST_OK)
        result = CheckPets(opponent);

    if (result != PET_BATTLE_REQUEST_OK)
    {
        for (auto&& player : { challenger, opponent })
            player->GetSession()->SendPetBattleRequestFailed(result);
        return;
    }

    // other challenges are over for both of them
    RemoveDuelRequests(challenger->GetGUID());
    RemoveDuelRequests(opponent->GetGUID());

    request.Type = PET_BATTLE_TYPE_PVP_DUEL;
    request.Challenger = challenger;
    request.Opponent = opponent;

    Player* players[PET_BATTLE_MAX_TEAMS] = { challenger, opponent };
    for (uint8 i = 0; i < PET_BATTLE_MAX_TEAMS; i++)
    {
        G3D::Vector3 const& position = request.TeamPositions[i];
        players[i]->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED | UNIT_FLAG_IMMUNE_TO_NPC);
        if (players[i]->GetExactDist2d(position.x, position.y) > 1.0f)
            players[i]->GetMotionMaster()->MovePoint(0, position.x, position.y, position.z);
    }

    Create(request);
}

// tells the challenged player that there is no challenge anymore
void PetBattleSystem::RemoveDuelRequest(PetBattleDuelRequestStore::iterator itr)
{
    ObjectGuid opponentGuid = itr->second.Request.OpponentGuid;
    m_duelRequests.erase(itr);

    if (Player* opponent = ObjectAccessor::FindPlayer(opponentGuid))
        opponent->GetSession()->SendPetBattleRequestFailed(PET_BATTLE_REQUEST_DECLINED);
}

// removes the challenges of a player and the ones for this player
void PetBattleSystem::RemoveDuelRequests(ObjectGuid guid)
{
    auto ownRequest = m_duelRequests.find(guid);
    if (ownRequest != m_duelRequests.end())
        RemoveDuelRequest(ownRequest);

    for (auto itr = m_duelRequests.begin(); itr != m_duelRequests.end();)
    {
        if (itr->second.Request.OpponentGuid != guid)
        {
            ++itr;
            continue;
        }

        if (Player* challenger = ObjectAccessor::FindPlayer(itr->first))
            challenger->GetSession()->SendPetBattleRequestFailed(PET_BATTLE_REQUEST_DECLINED);
        itr = m_duelRequests.erase(itr);
    }
}

void PetBattleSystem::RemoveExpiredDuelRequests()
{
    time_t now = time(nullptr);
    for (auto itr = m_duelRequests.begin(); itr != m_duelRequests.end();)
    {
        if (itr->second.ExpireTime <= now)
            itr = m_duelRequests.erase(itr);
        else
            ++itr;
    }
}

// -------------------------------------------------------------------------------

// All three slots must be ready for a battle. Returns the sum of the pet levels, or 0 if they aren't.
uint32 PetBattleSystem::CheckQueueSlots(Player* player, std::vector<uint32>& results)
{
    auto& battlePetMgr = player->GetBattlePetMgr();

    uint32 levelSum = 0;
    bool ready = true;
    for (uint8 i = 0; i < BATTLE_PET_MAX_LOADOUT_SLOTS; i++)
    {
        uint32 result = PET_BATTLE_QUEUE_SLOT_OK;
        if (!battlePetMgr.HasLoadoutSlot(i))
            result = PET_BATTLE_QUEUE_SLOT_LOCKED;
        else if (!battlePetMgr.GetLoadoutSlot(i))
            result = PET_BATTLE_QUEUE_SLOT_EMPTY;
        else if (BattlePet* battlePet = battlePetMgr.GetBattlePet(battlePetMgr.GetLoadoutSlot(i)))
        {
            if (!battlePet->IsAlive())
                result = PET_BATTLE_QUEUE_SLOT_DEAD;
            else if (!sBattlePetSpeciesStore.LookupEntry(battlePet->GetSpecies()))
                result = PET_BATTLE_QUEUE_SLOT_NO_SPECIES;
            else if (HasBattlePetSpeciesFlag(battlePet->GetSpecies(), BATTLE_PET_FLAG_COMPANION))
                result = PET_BATTLE_QUEUE_SLOT_CANT_BATTLE;

            levelSum += battlePet->GetLevel();
        }
        else
            result = PET_BATTLE_QUEUE_SLOT_NO_PET;

        ready &= result == PET_BATTLE_QUEUE_SLOT_OK;
        results.push_back(result);
    }

    return ready ? levelSum : 0;
}

void PetBattleSystem::JoinQueue(Player* player)
{
    std::vector<uint32> slotResults;
    uint32 levelSum = CheckQueueSlots(player, slotResults);

    uint32 status = PET_BATTLE_QUEUE_STATUS_QUEUED;
    if (!levelSum)
        status = PET_BATTLE_QUEUE_STATUS_SLOTS;
    else if (player->GetRace() == RACE_PANDAREN_NEUTRAL)
        status = PET_BATTLE_QUEUE_STATUS_NEUTRAL;
    else if (m_queue.find(player->GetGUID()) != m_queue.end())
        status = PET_BATTLE_QUEUE_STATUS_ALREADY_QUEUED;
    else if (GetPlayerPetBattle(player->GetGUID()))
        status = PET_BATTLE_QUEUE_STATUS_IN_BATTLE;

    if (status == PET_BATTLE_QUEUE_STATUS_QUEUED)
    {
        PetBattleQueueTicket& ticket = m_queue[player->GetGUID()];
        ticket.JoinTime = time(nullptr);
        ticket.Team     = player->GetTeam();
        ticket.LevelSum = levelSum;
    }

    player->GetSession()->SendPetBattleQueueStatus(time(nullptr), status, m_queueBattles ? m_queueWaitTime / m_queueBattles : 0, 0, slotResults);
}

void PetBattleSystem::LeaveQueue(Player* player)
{
    auto itr = m_queue.find(player->GetGUID());
    if (itr == m_queue.end())
        return;

    if (itr->second.Match)
        RequeuePlayer(itr->second.Match, PET_BATTLE_QUEUE_STATUS_OPPONENT_REMOVED);

    RemoveFromQueue(player->GetGUID(), PET_BATTLE_QUEUE_STATUS_REMOVED);
}

void PetBattleSystem::SendQueueStatus(ObjectGuid guid, uint32 status)
{
    auto itr = m_queue.find(guid);
    if (itr == m_queue.end())
        return;

    if (Player* player = ObjectAccessor::FindConnectedPlayer(guid))
        player->GetSession()->SendPetBattleQueueStatus(itr->second.JoinTime, status, m_queueBattles ? m_queueWaitTime / m_queueBattles : 0,
            time(nullptr) - itr->second.JoinTime);
}

// the proposed battle doesn't happen, but the player didn't cause it and keeps the place in the queue
void PetBattleSystem::RequeuePlayer(ObjectGuid guid, uint32 status)
{
    auto itr = m_queue.find(guid);
    if (itr == m_queue.end())
        return;

    itr->second.Match.Clear();
    itr->second.Accepted = false;
    SendQueueStatus(guid, status);
}

void PetBattleSystem::RemoveFromQueue(ObjectGuid guid, uint32 status)
{
    SendQueueStatus(guid, status);
    m_queue.erase(guid);
}

void PetBattleSystem::UpdateQueue()
{
    time_t now = time(nullptr);

    // proposed battles that nobody wanted to start
    std::vector<ObjectGuid> expired;
    for (auto&& itr : m_queue)
        if (itr.second.Match && itr.second.ProposeTime + PET_BATTLE_QUEUE_ANSWER_TIME <= now)
            expired.push_back(itr.first);

    for (auto&& guid : expired)
    {
        if (m_queue[guid].Accepted)
            RequeuePlayer(guid, PET_BATTLE_QUEUE_STATUS_OPPONENT_REMOVED);
        else
            RemoveFromQueue(guid, PET_BATTLE_QUEUE_STATUS_NO_ANSWER);
    }

    auto isWaiting = [this](PetBattleQueueStore::value_type const& entry)
    {
        return !entry.second.Match && !GetPlayerPetBattle(entry.first) && ObjectAccessor::FindPlayer(entry.first);
    };

    for (auto&& itr : m_queue)
    {
        if (!isWaiting(itr))
            continue;

        SendQueueStatus(itr.first, PET_BATTLE_QUEUE_STATUS_UPDATE);

        // the strongest team of the same faction that isn't too different
        PetBattleQueueStore::value_type const* opponent = nullptr;
        for (auto&& other : m_queue)
        {
            if (other.first == itr.first || other.second.Team != itr.second.Team || !isWaiting(other))
                continue;

            if (std::abs(int32(other.second.LevelSum) - int32(itr.second.LevelSum)) > PET_BATTLE_QUEUE_MAX_LEVEL_DIFFERENCE)
                continue;

            if (!opponent || other.second.LevelSum > opponent->second.LevelSum)
                opponent = &other;
        }

        if (opponent)
            ProposeQueuedBattle(itr.first, opponent->first);
    }
}

void PetBattleSystem::ProposeQueuedBattle(ObjectGuid guid, ObjectGuid opponentGuid)
{
    auto propose = [this](ObjectGuid player, ObjectGuid opponent)
    {
        PetBattleQueueTicket& ticket = m_queue[player];
        ticket.Match       = opponent;
        ticket.ProposeTime = time(nullptr);
        ticket.Accepted    = false;
        ObjectAccessor::FindPlayer(player)->GetSession()->SendPetBattleQueueProposeMatch();
    };

    propose(guid, opponentGuid);
    propose(opponentGuid, guid);
}

void PetBattleSystem::AnswerQueueProposal(Player* player, bool accepted)
{
    auto itr = m_queue.find(player->GetGUID());
    if (itr == m_queue.end() || !itr->second.Match)
        return;

    ObjectGuid opponentGuid = itr->second.Match;
    if (!accepted)
    {
        RequeuePlayer(opponentGuid, PET_BATTLE_QUEUE_STATUS_OPPONENT_DECLINED);
        RemoveFromQueue(player->GetGUID(), PET_BATTLE_QUEUE_STATUS_DECLINED);
        return;
    }

    itr->second.Accepted = true;

    auto opponent = m_queue.find(opponentGuid);
    if (opponent != m_queue.end() && opponent->second.Accepted)
        StartQueuedBattle(player->GetGUID(), opponentGuid);
}

bool PetBattleSystem::IsReadyForQueuedBattle(Player* player)
{
    // there is no way back into some instances
    if (!player || player->IsBeingTeleported() || player->GetMap()->Instanceable())
        return false;

    std::vector<uint32> slotResults;
    return CheckPlayer(player) == PET_BATTLE_REQUEST_OK && CheckQueueSlots(player, slotResults);
}

void PetBattleSystem::StartQueuedBattle(ObjectGuid guid, ObjectGuid opponentGuid)
{
    ObjectGuid guids[PET_BATTLE_MAX_TEAMS] = { guid, opponentGuid };
    Player* players[PET_BATTLE_MAX_TEAMS];
    bool ready[PET_BATTLE_MAX_TEAMS];
    for (uint8 i = 0; i < PET_BATTLE_MAX_TEAMS; i++)
    {
        players[i] = ObjectAccessor::FindPlayer(guids[i]);
        ready[i] = IsReadyForQueuedBattle(players[i]);
    }

    auto const& positions = sObjectMgr->GetPetBattlePvpPositions();
    if (!ready[0] || !ready[1] || positions.empty())
    {
        for (uint8 i = 0; i < PET_BATTLE_MAX_TEAMS; i++)
        {
            if (ready[i] && !positions.empty())
                RequeuePlayer(guids[i], PET_BATTLE_QUEUE_STATUS_OPPONENT_REMOVED);
            else
                RemoveFromQueue(guids[i], PET_BATTLE_QUEUE_STATUS_REMOVED);
        }
        return;
    }

    for (uint8 i = 0; i < PET_BATTLE_MAX_TEAMS; i++)
    {
        m_queueWaitTime += time(nullptr) - m_queue[guids[i]].JoinTime;
        m_queueBattles++;

        RemoveFromQueue(guids[i], PET_BATTLE_QUEUE_STATUS_MATCH_STARTS);
        RemoveDuelRequests(guids[i]);
    }

    PetBattlePvpPosition const& position = Trinity::Containers::SelectRandomContainerElement(positions);

    PetBattleRequest request;
    request.Type = PET_BATTLE_TYPE_PVP_MATCHMAKING;
    request.Challenger = players[0];
    request.Opponent = players[1];
    request.OpponentGuid = opponentGuid;
    request.LocationResult = PET_BATTLE_REQUEST_OK;
    request.BattleOrigin = position.Origin;
    request.BattleFacing = position.Facing;
    for (uint8 i = 0; i < PET_BATTLE_MAX_TEAMS; i++)
        request.TeamPositions[i] = position.Teams[i];

    Create(request);

    for (uint8 i = 0; i < PET_BATTLE_MAX_TEAMS; i++)
    {
        WorldLocation oldPosition = players[i]->GetWorldLocation();
        G3D::Vector3 const& own = position.Teams[i];
        G3D::Vector3 const& enemy = position.Teams[!i];

        // creatures there must not attack while the player is waiting
        players[i]->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED | UNIT_FLAG_IMMUNE_TO_NPC);
        if (!players[i]->TeleportTo(position.MapId, own.x, own.y, own.z, Position::NormalizeOrientation(std::atan2(enemy.y - own.y, enemy.x - own.x))))
        {
            // nobody has seen the battle yet, this also sends back a player who is already on the way
            GetPlayerPetBattle(guids[i])->EndBattle(nullptr);
            return;
        }

        // a player who hasn't returned from the last battle yet goes back to the place before it
        PetBattleReturnPosition& returnPosition = m_returnPositions.emplace(guids[i], PetBattleReturnPosition{ oldPosition }).first->second;
        returnPosition.ReturnTime = 0;
    }
}

// Sends a player back to the place before a queued battle. Other players stay where they are.
void PetBattleSystem::ReturnPlayer(Player* player, time_t delay /*= 0*/)
{
    auto itr = m_returnPositions.find(player->GetGUID());
    if (itr == m_returnPositions.end())
        return;

    // the battle still goes on
    auto petBattle = GetPlayerPetBattle(player->GetGUID());
    if (petBattle && !petBattle->IsEnding())
        return;

    itr->second.ReturnTime = time(nullptr) + delay;
}

void PetBattleSystem::ReturnPlayers()
{
    time_t now = time(nullptr);
    for (auto itr = m_returnPositions.begin(); itr != m_returnPositions.end();)
    {
        Player* player = ObjectAccessor::FindConnectedPlayer(itr->first);
        auto petBattle = GetPlayerPetBattle(itr->first);
        bool inBattle = petBattle && !petBattle->IsEnding();
        if (player && (inBattle || !itr->second.ReturnTime || itr->second.ReturnTime > now || !player->IsInWorld() || player->IsBeingTeleported()))
        {
            ++itr;
            continue;
        }

        if (player)
            player->TeleportTo(itr->second.Position);
        itr = m_returnPositions.erase(itr);
    }
}

// Must be called before the player is saved, the battle changes the health of the pets. The player can be teleported by this.
void PetBattleSystem::PlayerLogout(Player* player)
{
    LeaveQueue(player);
    RemoveDuelRequests(player->GetGUID());
    ForfietBattle(player->GetGUID());

    auto itr = m_returnPositions.find(player->GetGUID());
    if (itr != m_returnPositions.end())
    {
        if (player->FindMap())
            player->TeleportTo(itr->second.Position);
        m_returnPositions.erase(itr);
    }
}

void PetBattleSystem::Create(PetBattleRequest const& request)
{
    uint32 battleId = m_globalPetBattleId++;
    auto petBattle = new PetBattle{ battleId, request };

    m_playerPetBattles[request.Challenger->GetGUID()] = battleId;
    if (request.Type != PET_BATTLE_TYPE_PVE)
        m_playerPetBattles[request.Opponent->GetGUID()] = battleId;

    m_petBattles[battleId] = petBattle;
}

void PetBattleSystem::Remove(PetBattle* petBattle)
{
    if (!petBattle)
        return;

    if (uint64 guid = petBattle->GetTeam(PET_BATTLE_TEAM_CHALLANGER)->GetOwnerGuid())
        m_playerPetBattles.erase(guid);
    if (uint64 guid = petBattle->GetTeam(PET_BATTLE_TEAM_OPPONENT)->GetOwnerGuid())
        m_playerPetBattles.erase(guid);

    m_petBattles.erase(petBattle->GetId());
    delete petBattle;
}

void PetBattleSystem::ForfietBattle(uint64 guid)
{
    // make sure player is currently in a pet battle
    auto petBattle = GetPlayerPetBattle(guid);
    if (!petBattle)
        return;

    auto team = petBattle->GetTeam(guid);
    ASSERT(team);

    ForfietBattle(petBattle, team);
}

void PetBattleSystem::ForfietBattle(PetBattle* petBattle, PetBattleTeam* team)
{
    if (!petBattle || !team)
        return;

    petBattle->EndBattle(team, true);
}

PetBattle* PetBattleSystem::GetPlayerPetBattle(uint64 guid)
{
    // find players pet battle id
    auto playerPetBattle = m_playerPetBattles.find(guid);
    if (playerPetBattle == m_playerPetBattles.end())
        return nullptr;

    // find players pet battle instance
    auto petBattle = m_petBattles.find(playerPetBattle->second);
    if (petBattle == m_petBattles.end())
        return nullptr;

    return petBattle->second;
}