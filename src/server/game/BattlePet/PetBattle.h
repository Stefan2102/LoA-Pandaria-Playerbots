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

#ifndef PET_BATTLE_H
#define PET_BATTLE_H

#include "BattlePet.h"

enum PetBattleMisc
{
    PET_BATTLE_MAX_TEAM_PETS    = 3,

    PET_BATTLE_NULL_PET_INDEX   = -1,

    PET_BATTLE_SYSTEM_UPDATE_BATTLE_TIMER   = 300,

    PET_BATTLE_PVP_ROUND_TIME               = 30000,    // time to make a move in a battle between players
    PET_BATTLE_MAX_WALK_TIME                = 5000,     // time to reach the place of the battle
    PET_BATTLE_MAX_TELEPORT_TIME            = 60000,    // the same for players from the queue, who come from anywhere
    PET_BATTLE_DUEL_REQUEST_TIME            = 70,       // seconds, the client already gives up after 60
    PET_BATTLE_RESULT_TIME                  = 60,       // seconds to look at the result before the way back from a queued battle

    PET_BATTLE_QUEUE_UPDATE_TIMER           = 1000,
    PET_BATTLE_QUEUE_ANSWER_TIME            = 60,       // seconds to accept a proposed battle
    PET_BATTLE_QUEUE_MAX_LEVEL_DIFFERENCE   = 5         // between the sums of the pet levels of both teams
};

float const PET_BATTLE_DUEL_DISTANCE = 10.0f;

// sent in SMSG_PET_BATTLE_REQUEST_FAILED
enum PetBattleRequestReason
{
    PET_BATTLE_REQUEST_FAILED                           = 0,
    PET_BATTLE_REQUEST_NOT_HERE                         = 1,
    PET_BATTLE_REQUEST_NOT_DURING_FLYING                = 2,
    PET_BATTLE_REQUEST_GROUND_NOT_ENOUGHT_SMOOTH        = 3,
    PET_BATTLE_REQUEST_AREA_NOT_CLEAR                   = 4,
    PET_BATTLE_REQUEST_ALREADY_IN_COMBAT                = 5,
    PET_BATTLE_REQUEST_DEAD                             = 6,
    PET_BATTLE_REQUEST_SEATED                           = 7,
    PET_BATTLE_REQUEST_NOT_VALID_TARGET                 = 8,
    PET_BATTLE_REQUEST_TOO_FAR                          = 9,
    PET_BATTLE_REQUEST_INVALID_TARGET                   = 10,
    PET_BATTLE_REQUEST_NEED_TO_BE_TRAINER               = 11,
    PET_BATTLE_REQUEST_DECLINED                         = 12,
    PET_BATTLE_REQUEST_ALREADY_IN_PETBATTLE             = 13,
    PET_BATTLE_REQUEST_NEED_PET_IN_SLOTS                = 14,
    PET_BATTLE_REQUEST_PET_ALL_DEAD                     = 15,
    PET_BATTLE_REQUEST_NEED_AT_LEAST_1_PET_IN_SLOT      = 16,
    PET_BATTLE_REQUEST_CODEX_LOCKED_BY_AN_ANOTHER_USER  = 17,
    PET_BATTLE_REQUEST_TARGET_IN_A_BATTLEPET            = 18,
    PET_BATTLE_REQUEST_OK                               = 21    // also the location result of a usable battle location
};

// names extracted from 'FrameXML/SharedPetBattleTemplates.lua'
enum PetBattleAbilityProcType
{
    PET_BATTLE_ABILITY_PROC_ON_NONE                     = -1,
    PET_BATTLE_ABILITY_PROC_ON_APPLY                    = 0,
    PET_BATTLE_ABILITY_PROC_ON_DAMAGE_TAKEN             = 1,
    PET_BATTLE_ABILITY_PROC_ON_DAMAGE_DEALT             = 2,
    PET_BATTLE_ABILITY_PROC_ON_HEAL_TAKEN               = 3,
    PET_BATTLE_ABILITY_PROC_ON_HEAL_DEALT               = 4,
    PET_BATTLE_ABILITY_PROC_ON_AURA_REMOVED             = 5,
    PET_BATTLE_ABILITY_PROC_ON_ROUND_START              = 6,
    PET_BATTLE_ABILITY_PROC_ON_ROUND_END                = 7,
    PET_BATTLE_ABILITY_PROC_ON_TURN                     = 8,
    PET_BATTLE_ABILITY_PROC_ON_ABILITY                  = 9,
    PET_BATTLE_ABILITY_PROC_ON_SWAP_IN                  = 10,
    PET_BATTLE_ABILITY_PROC_ON_SWAP_OUT                 = 11,
};

// -------------------------------------------------------------------------------

// used to track abilities that last multiple turns
struct PetBattleActiveAbility
{
    uint32 AbilityId = 0;
    uint8 TurnsPassed = 0;
    uint8 TurnsTotal = 0;
};

// -------------------------------------------------------------------------------

enum PetBattleMoveType
{
    PET_BATTLE_MOVE_TYPE_REQUEST_LEAVE                  = 0,
    PET_BATTLE_MOVE_TYPE_CAST                           = 1,
    PET_BATTLE_MOVE_TYPE_SWAP_OR_PASS                   = 2,
    PET_BATTLE_MOVE_TYPE_CATCH                          = 3,
    PET_BATTLE_MOVE_TYPE_LEAVE_PETBATTLE                = 4,
    PET_BATTLE_MOVE_MAX                                 = 5
};

struct PendingRoundMove
{
    uint8 MoveType = PET_BATTLE_MOVE_TYPE_SWAP_OR_PASS;
    ::BattlePet* BattlePet = nullptr;                   // swap target, no pet means the turn is passed
    uint32 AbilityId = 0;
};

// -------------------------------------------------------------------------------

// TODO: check if there are anymore flags
enum PetBattleTeamInputFlags
{
    PET_BATTLE_TEAM_INPUT_FLAG_NONE                     = 0x00,
    PET_BATTLE_TEAM_INPUT_FLAG_LOCK_ABILITY_1           = 0x01,
    PET_BATTLE_TEAM_INPUT_FLAG_LOCK_ABILITY_2           = 0x02,
    PET_BATTLE_TEAM_INPUT_FLAG_LOCK_PET_SWAP            = 0x04,
    PET_BATTLE_TEAM_INPUT_FLAG_SELECT_NEW_PET           = 0x08
};

typedef std::vector<BattlePet*> BattlePetStore;
typedef std::set<BattlePet*> BattlePetSetStore;

class PetBattleTeam
{
public:
    PetBattleTeam(PetBattle* parent, PetBattleTeamIndex teamIndex)
        : m_petBattle(parent), m_teamIndex(teamIndex) { }

    PetBattle* GetParentBattle() const { return m_petBattle; }
    Player* GetOwner() const { return m_owner; }
    uint64 GetOwnerGuid() const { return m_ownerGuid; }
    uint32 GetWildBattlePetMapId() const { return m_wildBattlePetMapId; }
    ObjectGuid GetCreatureGuid() const { return m_creatureGuid; }
    uint32 GetTrainerEntry() const { return m_trainerEntry; }
    uint32 GetTrainerDisplayId() const { return m_trainerDisplayId; }
    uint8 GetTeamIndex() const { return m_teamIndex; }

    bool IsWild() const { return !m_owner && !m_trainerEntry; }
    bool IsTrainer() const { return m_trainerEntry != 0; }
    bool IsControlledByPlayer() const { return m_owner != nullptr; }

    int8 ConvertToGlobalIndex(int8 localPetIndex) const;
    int8 ConvertToLocalIndex(int8 globalPetIndex) const;

    BattlePet* GetPet(uint32 index);
    BattlePet* GetActivePet() const { return m_activePet; }
    void SetActivePet(BattlePet* battlePet);
    void SelectFrontPet(BattlePet* battlePet);

    bool HasLivingPet() const;
    bool IsValidBattlePet(BattlePet* battlePet) const;

    void GetAvaliablePets(BattlePetStore &avaliablePets) const;
    void GetBackPets(BattlePetStore& backPets) const;
    bool CanSwap(BattlePet* battlePet = nullptr) const;

    bool HasMultipleTurnAbility() const;
    bool CanAct() const;

    bool IsReady() const { return m_ready; }

    // the player stands at the place of the team
    bool IsPlaced() const { return m_placed; }
    void SetPlaced() { m_placed = true; }

    void SetPendingMove(uint8 moveType, uint32 abilityId, BattlePet* newActivePet);
    PendingRoundMove GetPendingMove() { return m_pendingMove; }

    void ActivePetPrepareCast(uint32 abilityId);
    bool CanActivePetCast(uint32 abilityId) const;
    void DoCasts(int8 procType = PET_BATTLE_ABILITY_PROC_ON_NONE);

    uint8 GetTrapStatus() const;

    void AddPlayer(Player* player);
    void AddWildBattlePet(Creature* creature);
    void AddTrainer(Creature* trainer);
    void AddComputerPet(BattlePetSpeciesEntry const* speciesEntry, uint8 level, uint8 quality, uint8 breed);

    void ResetActiveAbility();

    void ReduceCooldowns();
    void TurnFinished();
    void ChooseComputerMove();

    uint8 GetInputStatusFlags() const;

    BattlePetStore BattlePets;
    BattlePetSetStore SeenAction;                       // contains battle pets that have contributed to the battle

    PetBattleActiveAbility ActiveAbility;

private:
    PetBattle* m_petBattle;

    Player* m_owner = nullptr;
    uint64 m_ownerGuid = 0;
    uint32 m_wildBattlePetMapId = 0;
    ObjectGuid m_creatureGuid;                          // wild battle pet or trainer the team belongs to
    uint32 m_trainerEntry = 0;
    uint32 m_trainerDisplayId = 0;
    std::vector<std::unique_ptr<BattlePet>> m_computerPets; // pets of a trainer and wild pets only exist during the battle
    BattlePet* m_activePet = nullptr;
    PetBattleTeamIndex m_teamIndex;
    bool m_ready = false;
    bool m_placed = false;
    PendingRoundMove m_pendingMove;
};

// -------------------------------------------------------------------------------

enum PetBattleEffectTargetEx : uint8
{
    PET_BATTLE_EFFECT_TARGET_EX_STAT_CHANGE     = 0,
    PET_BATTLE_EFFECT_TARGET_EX_STATE           = 1,
    PET_BATTLE_EFFECT_TARGET_EX_ABILITY_CHANGE  = 2,
    PET_BATTLE_EFFECT_TARGET_EX_PET             = 3,
    PET_BATTLE_EFFECT_TARGET_EX_NONE            = 4,
    PET_BATTLE_EFFECT_TARGET_EX_TRIGGER_ABILITY = 5,
    PET_BATTLE_EFFECT_TARGET_EX_NPC_EMOTE       = 6,
    PET_BATTLE_EFFECT_TARGET_EX_AURA            = 7,
};

struct PetBattleEffectTarget
{
    PetBattleEffectTargetEx Type;
    int8 Target;

    union
    {
        uint32 Health;
        uint32 StatValue;

        struct
        {
            uint32 AuraInstanceId;
            uint32 AbilityId;
            int32  RoundsRemaing;
            uint32 CurrentRound;
        } Aura;

        struct
        {
            uint32 StateId;
            uint32 Value;
        } State;

        uint32 TriggeredAbility;
    } Data;
};

// -------------------------------------------------------------------------------

typedef std::vector<PetBattleEffectTarget> PetBattleEffectTargetStore;

enum PetBattleEffectType : uint8
{
    PET_BATTLE_EFFECT_SET_HEALTH            = 0,
    PET_BATTLE_EFFECT_AURA_APPLY            = 1,
    PET_BATTLE_EFFECT_AURA_REMOVE           = 2,
    PET_BATTLE_EFFECT_AURA_CHANGE           = 3,
    PET_BATTLE_EFFECT_ACTIVE_PET            = 4,
    PET_BATTLE_EFFECT_CATCH                 = 5,
    PET_BATTLE_EFFECT_SET_STATE             = 6,
    PET_BATTLE_EFFECT_SET_MAX_HEALTH        = 7,
    PET_BATTLE_EFFECT_SET_SPEED             = 8,
    PET_BATTLE_EFFECT_SET_POWER             = 9,
    PET_BATTLE_EFFECT_TRIGGER_ABILITY       = 10,
    PET_BATTLE_EFFECT_ABILITY_CHANGE        = 11,
    PET_BATTLE_EFFECT_NPC_EMOTE             = 12,
    PET_BATTLE_EFFECT_AURA_PROCESSING_BEGIN = 13,
    PET_BATTLE_EFFECT_AURA_PROCESSING_END   = 14
};

enum PetBattleEffectFlags : uint32
{
    PET_BATTLE_EFFECT_FLAG_NONE             = 0x00000,
    PET_BATTLE_EFFECT_FLAG_SKIP_TURN        = 0x00001,
    PET_BATTLE_EFFECT_FLAG_MISS             = 0x00002,
    PET_BATTLE_EFFECT_FLAG_CRITICAL         = 0x00004,
    PET_BATTLE_EFFECT_FLAG_BLOCKED          = 0x00008,
    PET_BATTLE_EFFECT_FLAG_DODGE            = 0x00010,
    PET_BATTLE_EFFECT_FLAG_HEAL             = 0x00020,
    PET_BATTLE_EFFECT_FLAG_REFLECT          = 0x00080,
    PET_BATTLE_EFFECT_FLAG_ABSORB           = 0x00100,
    PET_BATTLE_EFFECT_FLAG_IMMUNE           = 0x00200,
    PET_BATTLE_EFFECT_FLAG_STRONG           = 0x00400,
    PET_BATTLE_EFFECT_FLAG_WEAK             = 0x00800,
    PET_BATTLE_EFFECT_FLAG_HIT              = 0x01000,  // probably
    PET_BATTLE_EFFECT_FLAG_REFRESH          = 0x02000,  // an aura starts again

    PET_BATTLE_EFFECT_FAIL_MASK = PET_BATTLE_EFFECT_FLAG_SKIP_TURN | PET_BATTLE_EFFECT_FLAG_MISS | PET_BATTLE_EFFECT_FLAG_BLOCKED | PET_BATTLE_EFFECT_FLAG_DODGE
        | PET_BATTLE_EFFECT_FLAG_REFLECT | PET_BATTLE_EFFECT_FLAG_ABSORB | PET_BATTLE_EFFECT_FLAG_IMMUNE
};

class PetBattleEffect
{
public:
    PetBattleEffect(PetBattleEffectType type, int8 source = PET_BATTLE_NULL_PET_INDEX, uint32 flags = PET_BATTLE_EFFECT_FLAG_NONE, uint32 abilityEffect = 0)
        : m_type(type), m_source(source), m_flags(flags), m_abilityEffect(abilityEffect) { }

    PetBattleEffectType GetType() const { return m_type; }
    uint32 GetFlags() const { return m_flags; }
    int8 GetSource() const { return m_source; }
    uint32 GetAbilityEffect() const { return m_abilityEffect; }
    uint16 GetTurn() const { return m_turn; }
    uint8 GetStackDepth() const { return m_stackDepth; }
    uint16 GetSourceAura() const { return m_sourceAura; }

    void SetTurn(uint16 turn, uint8 stackDepth) { m_turn = turn; m_stackDepth = stackDepth; }
    void SetSourceAura(uint16 sourceAura) { m_sourceAura = sourceAura; }
    void SetNoTarget();
    void SetActivePet(int8 target);
    void UpdateHealth(int8 target, uint32 health);
    void UpdateState(int8 target, uint32 state, uint32 value);
    void UpdateAura(int8 targetPet, uint32 auraInstance, uint32 ability, int32 duration, uint32 turn);
    void UpdateStat(int8 targetPet, uint32 value);
    void UpdateTriggeredAbility(int8 targetPet, uint32 ability);

    PetBattleEffectTargetStore Targets;

private:
    PetBattleEffectType m_type;
    int8 m_source;
    uint32 m_flags;                                     // PetBattleEffectFlags
    uint32 m_abilityEffect;
    uint16 m_turn = 0;
    uint8  m_stackDepth = 0;
    uint16 m_sourceAura = 0;                            // aura the effect comes from
};


// Client states for pet battle
//
// LE_PET_BATTLE_STATE_CREATED                  1
// LE_PET_BATTLE_STATE_WAITING_PRE_BATTLE       2
// LE_PET_BATTLE_STATE_ROUND_IN_PROGRESS        3
// LE_PET_BATTLE_STATE_WAITING_FOR_FRONT_PETS   4
// LE_PET_BATTLE_STATE_CREATED_FAILED           5
// LE_PET_BATTLE_STATE_FINAL_ROUND              6
// LE_PET_BATTLE_STATE_FINISHED                 7

// Our internal values, from current view of problem
enum class PetBattleState
{
    Created,
    WaitingForFrontPets,
    InProgress,
    WaitingForReplacements,     // a front pet died and its player has to choose the next one
    Finished,
    Interrupted,        // Happens when another player attacks you while pet battle is active (action from map upadte, can't end battle right now)
};

enum PetBattleType
{
    PET_BATTLE_TYPE_PVE                     = 0,
    PET_BATTLE_TYPE_PVP_DUEL                = 1,
    PET_BATTLE_TYPE_PVP_MATCHMAKING         = 2
};

enum PetBattleRoundResult
{
    PET_BATTLE_ROUND_RESULT_NONE            = 0,
    PET_BATTLE_ROUND_RESULT_INITIALISE      = 1,
    PET_BATTLE_ROUND_RESULT_NORMAL          = 2,
    PET_BATTLE_ROUND_RESULT_CATCH_OR_KILL   = 3
};

// sent in SMSG_PET_BATTLE_QUEUE_STATUS
enum PetBattleQueueStatus
{
    PET_BATTLE_QUEUE_STATUS_QUEUED              = 1,
    PET_BATTLE_QUEUE_STATUS_UPDATE              = 2,    // only new waiting times
    PET_BATTLE_QUEUE_STATUS_ALREADY_QUEUED      = 3,
    PET_BATTLE_QUEUE_STATUS_JOIN_FAILED         = 4,
    PET_BATTLE_QUEUE_STATUS_SLOTS               = 5,    // at least one slot can't be used, see PetBattleQueueSlotResult
    PET_BATTLE_QUEUE_STATUS_NEUTRAL             = 7,    // no faction yet
    PET_BATTLE_QUEUE_STATUS_MATCH_STARTS        = 8,
    PET_BATTLE_QUEUE_STATUS_DECLINED            = 9,
    PET_BATTLE_QUEUE_STATUS_OPPONENT_DECLINED   = 10,   // back to the queue
    PET_BATTLE_QUEUE_STATUS_NO_ANSWER           = 11,
    PET_BATTLE_QUEUE_STATUS_REMOVED             = 12,
    PET_BATTLE_QUEUE_STATUS_OPPONENT_REMOVED    = 14,   // back to the queue
    PET_BATTLE_QUEUE_STATUS_IN_BATTLE           = 20
};

enum PetBattleQueueSlotResult
{
    PET_BATTLE_QUEUE_SLOT_OK                    = 0,
    PET_BATTLE_QUEUE_SLOT_LOCKED                = 1,
    PET_BATTLE_QUEUE_SLOT_EMPTY                 = 2,
    PET_BATTLE_QUEUE_SLOT_NO_SPECIES            = 4,
    PET_BATTLE_QUEUE_SLOT_CANT_BATTLE           = 5,
    PET_BATTLE_QUEUE_SLOT_DEAD                  = 7,
    PET_BATTLE_QUEUE_SLOT_NO_PET                = 8
};

enum PetBattleTrapStatus
{
    PET_BATTLE_TRAP_STATUS_DISABLED             = 0,
    PET_BATTLE_TRAP_STATUS_ENABLED              = 1,
    PET_BATTLE_TRAP_STATUS_NO_TRAP              = 2,        // no pet has reached level 3 yet
    PET_BATTLE_TRAP_STATUS_CANT_TRAP_DEAD_PET   = 3,
    PET_BATTLE_TRAP_STATUS_HEALTH_TOO_HIGH      = 4,
    PET_BATTLE_TRAP_STATUS_TOO_MANY_PETs        = 5,
    PET_BATTLE_TRAP_STATUS_NOT_CAPTURABLE       = 6,
    PET_BATTLE_TRAP_STATUS_CANT_TRAP_NPC_PET    = 7,
    PET_BATTLE_TRAP_STATUS_ALREADY_TRAPPED      = 8
};

struct PetBattleRequest
{
    // Data to read from packet
    ObjectGuid OpponentGuid;
    uint32 LocationResult = 0;                          // name dumped from client, use unknown

    G3D::Vector3 BattleOrigin;
    G3D::Vector3 TeamPositions[PET_BATTLE_MAX_TEAMS];
    float BattleFacing = 0.0f;

    // Data for creation of pet battle
    PetBattleType Type = PET_BATTLE_TYPE_PVE;
    bool TrainerBattle = false;                         // PvE only, the opponent is a trainer and not a wild battle pet
    Player* Challenger = nullptr;
    Unit* Opponent = nullptr;
};

typedef std::vector<PetBattleEffect> PetBattleEffectStore;
typedef std::list<std::unique_ptr<BattlePetAura>> BattlePetAuraStore;
typedef std::vector<PetBattleTeam*> PetBattleTeamStore;

class PetBattle
{
public:
    PetBattle(uint32 battleId, PetBattleRequest const& request);

    ~PetBattle();

    void StartBattle();
    void EndBattle(PetBattleTeam* team, bool forfeit = false);
    void HandleRound();
    void Update(uint32 diff);

    void UseAbility(PetBattleTeam* team, BattlePetAbilityInfo const* ability, int8 procType);
    bool Cast(int8 caster, BattlePetAbilityInfo const* ability, uint8 turn, int8 procType, bool triggered = false, uint16 sourceAura = 0, int8 auraTarget = PET_BATTLE_OBJECT_NONE);
    void ExecuteTurn(PetBattleCast& cast, BattlePetAbilityTurnInfo const& turn);
    void TriggerAbility(int8 source, int8 target, uint32 abilityId, uint32 abilityEffect, uint16 sourceAura);
    void CastDamageProcs(PetBattleCast const& cast, int8 target);

    bool SwapActivePet(BattlePet* battlePet, int8 source = PET_BATTLE_OBJECT_NONE, uint32 abilityEffect = 0);
    void ReplaceDeadPet(PetBattleTeam* team, BattlePet* battlePet);
    bool KillPet(int8 killer, int8 victim, uint32 abilityEffect, uint16 sourceAura);
    void RevivePet(int8 source, int8 target, uint32 abilityEffect, uint16 sourceAura);
    void Catch(int8 source, int8 target, uint32 abilityEffect);
    bool LockActiveAbility(int8 target, int32 rounds);

    // pets, the ground of both teams and the weather, see PetBattleObjectIndex
    BattlePet* GetPet(int8 index) const;
    static PetBattleTeamIndex GetTeamOfObject(int8 object);
    int32 GetOwnState(int8 object, uint32 state) const;
    int32 GetState(int8 object, uint32 state) const;    // a pet also has the states of its ground and the weather
    void SetOwnState(int8 object, uint32 state, int32 value);

    void AddAura(int8 caster, int8 target, uint32 abilityId, int32 duration, uint8 maxAllowed, uint32 abilityEffect, uint32 flags = PET_BATTLE_EFFECT_FLAG_NONE, uint16 sourceAura = 0);
    void RemoveAura(BattlePetAura* aura, uint32 abilityEffect, int8 source = PET_BATTLE_OBJECT_NONE);
    void RemoveAllAuras(int8 target, uint32 exceptAbility = 0);
    void RemoveAurasWithState(int8 target, uint32 state, uint32 abilityEffect);
    void RefreshAuras(int8 target, uint32 abilityId, int32 duration);
    BattlePetAura* GetAura(int8 target, uint32 abilityId) const;
    BattlePetAura* GetAuraById(uint32 id) const;
    BattlePetAura* GetBlockingAura(int8 target) const;

    void UpdateStats(int8 pet, uint32 abilityEffect = 0, uint16 sourceAura = 0);
    void UpdateMaxHealth(int8 source, int8 object, uint32 abilityEffect, uint16 sourceAura);
    void UpdateFirstTeam() { m_firstTeam = GetFirstAttackingTeam(); }
    PetBattleTeamIndex GetFirstTeam() const { return m_firstTeam; }

    // Everything that happens gets a turn, a new one starts when another pet acts. Things that are caused by a triggered ability
    // are one level deeper than the things that caused it.
    PetBattleEffect CreateEffect(PetBattleEffectType type, int8 source, uint32 flags = PET_BATTLE_EFFECT_FLAG_NONE, uint32 abilityEffect = 0, uint16 sourceAura = 0);
    void EnterStack();
    void LeaveStack();

    void SendHealth(int8 source, int8 target, uint32 flags, uint32 abilityEffect, uint16 sourceAura);
    void SendState(int8 source, int8 target, uint32 state, uint32 flags, uint32 abilityEffect, uint16 sourceAura);
    void SendCatch(int8 source, int8 target, bool caught, uint32 abilityEffect, uint16 sourceAura);

    PetBattleTeamIndex GetFirstAttackingTeam();
    PetBattleTeam* GetWinningTeam() { return m_winningTeam; }

    uint32 GetId() const { return m_battleId; }
    uint8 GetType() const { return m_type; }
    uint32 GetRound() const { return m_round; }
    uint16 GetRemainingRoundTime() const;               // in seconds
    PetBattleState GetState() const { return m_state; }
    bool IsEnding() const { return m_ending; }
    uint8 GetRoundResult() const { return HasDeadFrontPet() ? PET_BATTLE_ROUND_RESULT_CATCH_OR_KILL : PET_BATTLE_ROUND_RESULT_NORMAL; }
    bool HasDeadFrontPet() const;
    bool IsTrainerBattle() const { return Opponent()->IsTrainer(); }
    BattlePet* GetCagedPet() const { return m_cagedPet; }

    PetBattleTeam* GetTeam(uint64 guid) const;
    PetBattleTeam* GetTeam(PetBattleTeamIndex team) const;
    PetBattleTeam* Challenger() const { return m_teams[PET_BATTLE_TEAM_CHALLANGER]; }
    PetBattleTeam* Opponent() const { return m_teams[PET_BATTLE_TEAM_OPPONENT]; }

    void AddEffect(PetBattleEffect const& effect) { m_effects.push_back(effect); }

private:
    bool PlacePlayers();
    void CancelBattle();
    void ReleasePlayer(Player* player);
    void HandleRoundTimeout();
    void ReplaceDeadPets(bool replaced = false);
    void ProcessAuras(PetBattleTeamIndex casterTeam);
    void CastAuraProcs(int8 procType, int8 pet, std::initializer_list<int8> objects);
    void CastRoundEndProcs();
    void RemoveExpiredAuras();
    void ResetTurns();
    void AdvanceTurn(int8 source);
    void SendMaxHealth(int8 source, int8 pet, uint32 abilityEffect, uint16 sourceAura);
    void ContinueBattle();
    void AwardPets(PetBattleTeam* team);
    void SaveCagedPet(Player* player);
    void GiveVictoryCredit(Player* player);

    void SendRoundResults();
    void SendFinalizeLocation(Player* player);
    void SendInitialUpdate(Player* player);
    void SendFirstRound(Player* player);
    void SendRoundResult(Player* player);
    void SendFinalRound(Player* player);
    void SendFinished(Player* player);

private:
    uint32 m_battleId;                                  // global id of the pet battle

    PetBattleTeam* m_teams[PET_BATTLE_MAX_TEAMS] = { }; // teams participating in the battle

    uint8 m_type;
    PetBattleRequest m_request;                         // place of the battle
    PetBattleState m_state = PetBattleState::Created;
    bool m_ending = false;                              // the players leave the battle, it is removed soon
    bool m_started = false;                             // the players know about the battle
    uint32 m_timer = 0;                                 // time since the players have to do something
    uint32 m_round = 0;
    PetBattleEffectStore m_effects;                     // current round effects
    std::vector<int8> m_deadPets;                       // global indexes of the pets that died in the current round
    bool m_forfeited = false;
    PetBattleTeamIndex m_firstTeam = PET_BATTLE_TEAM_CHALLANGER;    // acts first in the current round

    BattlePetAuraStore m_auras;                         // auras of the whole battle in the order they were applied
    uint16 m_lastAuraId = 0;

    // states of the ground of both teams and the weather
    std::array<std::array<int32, BATTLE_PET_MAX_STATES>, PET_BATTLE_OBJECT_MAX - PET_BATTLE_OBJECT_MAX_PETS> m_fieldStates = { };

    // last stats the client was told
    struct PetStats
    {
        uint16 Speed = 0;
        uint16 MaxHealth = 0;
    };
    std::array<PetStats, PET_BATTLE_OBJECT_MAX_PETS> m_petStats;

    struct TurnLevel
    {
        uint16 Turn = 0;
        int8 Source = PET_BATTLE_OBJECT_NONE;
    };
    std::vector<TurnLevel> m_turnLevels;                // the last one is the current level

    BattlePet* m_cagedPet = nullptr;
    PetBattleTeam* m_winningTeam = nullptr;
};

//          petBattleId
typedef std::map<uint32, PetBattle*> PetBattleStore;
//           playerGuid  petBattleId
typedef std::map<uint64, uint32> PlayerPetBattleStore;

typedef std::set<PetBattle*> PetBattleRemoveStore;

struct PetBattleDuelRequest
{
    PetBattleRequest Request;
    time_t ExpireTime = 0;
};

//           challenger
typedef std::map<ObjectGuid, PetBattleDuelRequest> PetBattleDuelRequestStore;

struct PetBattleQueueTicket
{
    time_t JoinTime = 0;
    uint32 Team = 0;
    uint32 LevelSum = 0;
    ObjectGuid Match;                                   // proposed opponent
    time_t ProposeTime = 0;
    bool Accepted = false;
};

typedef std::map<ObjectGuid, PetBattleQueueTicket> PetBattleQueueStore;

// place where a player was before a queued battle
struct PetBattleReturnPosition
{
    WorldLocation Position;
    time_t ReturnTime = 0;                              // 0 during the battle
};

typedef std::map<ObjectGuid, PetBattleReturnPosition> PetBattleReturnPositionStore;

class PetBattleSystem
{
public:
    static PetBattleSystem* instance()
    {
        static PetBattleSystem _instance;
        return &_instance;
    }

    PetBattleSystem()
        : m_globalPetBattleId(0), m_updatePetBattlesTimer(0) { }

    void Update(uint32 diff);

    void StartWildBattle(Player* player, PetBattleRequest& request);
    void StartTrainerBattle(Player* player, Creature* trainer);

    void RequestDuel(Player* challenger, PetBattleRequest& request);
    void AnswerDuel(Player* player, ObjectGuid guid, bool canceled);

    void JoinQueue(Player* player);
    void LeaveQueue(Player* player);
    void AnswerQueueProposal(Player* player, bool accepted);
    void ReturnPlayer(Player* player, time_t delay = 0);

    void PreparePlayer(Player* player, Unit* opponent, G3D::Vector3 const& opponentPosition);
    void PlayerLogout(Player* player);

    void Create(PetBattleRequest const& request);
    void Remove(PetBattle* petBattle);

    void ForfietBattle(uint64 guid);
    void ForfietBattle(PetBattle* petBattle, PetBattleTeam* team);

    PetBattle* GetPlayerPetBattle(uint64 guid);

private:
    PetBattleRequestReason CheckPlayer(Player* player);
    PetBattleRequestReason CheckLocation(Player* player, PetBattleRequest& request);
    PetBattleRequestReason CheckPets(Player* player);
    PetBattleRequestReason CheckLocationAndPets(Player* player, PetBattleRequest& request);
    PetBattleRequestReason CheckDuelOpponent(Player* challenger, Player* opponent);

    void StartDuel(Player* challenger, Player* opponent, PetBattleRequest& request);
    void RemoveDuelRequest(PetBattleDuelRequestStore::iterator itr);
    void RemoveDuelRequests(ObjectGuid guid);
    void RemoveExpiredDuelRequests();

    uint32 CheckQueueSlots(Player* player, std::vector<uint32>& results);
    bool IsReadyForQueuedBattle(Player* player);
    void UpdateQueue();
    void ProposeQueuedBattle(ObjectGuid guid, ObjectGuid opponentGuid);
    void StartQueuedBattle(ObjectGuid guid, ObjectGuid opponentGuid);
    void SendQueueStatus(ObjectGuid guid, uint32 status);
    void RequeuePlayer(ObjectGuid guid, uint32 status);
    void RemoveFromQueue(ObjectGuid guid, uint32 status);
    void ReturnPlayers();

    uint32 m_globalPetBattleId;
    PetBattleStore m_petBattles;                        // contains battle ids to pet battle instances
    PlayerPetBattleStore m_playerPetBattles;            // contains player GUIDs to battle ids

    uint32 m_updatePetBattlesTimer;
    PetBattleRemoveStore m_petBattlesToRemove;

    PetBattleDuelRequestStore m_duelRequests;           // challenges that wait for an answer

    PetBattleQueueStore m_queue;
    uint32 m_queueTimer = 0;
    uint64 m_queueWaitTime = 0;                         // of all players that got a battle
    uint32 m_queueBattles = 0;

    PetBattleReturnPositionStore m_returnPositions;
};

#define sPetBattleSystem PetBattleSystem::instance()

#endif // !PET_BATTLE_H
