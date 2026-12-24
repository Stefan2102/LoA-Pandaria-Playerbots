/*
* This file is part of the Legends of Azeroth Pandaria Project. See THANKS file for Copyright information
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
#include "BattlePetMgr.h"
#include "Chat.h"
#include "Common.h"
#include "DB2Enums.h"
#include "DB2Stores.h"
#include "Log.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "WorldSession.h"
#include "WorldPacket.h"
#include "BattlePetSpawnMgr.h"

void WorldSession::HandlePetBattleStartPvpMatchmaking(WorldPacket& /*recvData*/)
{
    if (!sWorld->getBoolConfig(CONFIG_PET_BATTLES_ENABLED))
    {
        ChatHandler(this).SendSysMessage("Pet battles are disabled");
        SendPetBattleQueueStatus(time(nullptr), PET_BATTLE_QUEUE_STATUS_JOIN_FAILED, 0, 0);
        return;
    }

    sPetBattleSystem->JoinQueue(GetPlayer());
}

void WorldSession::HandlePetBattleStopPvpMatchmaking(WorldPacket& recvData)
{
    // the ticket, a player can only have one
    recvData.rfinish();

    sPetBattleSystem->LeaveQueue(GetPlayer());
}

void WorldSession::HandlePetBattleQueueProposeMatchResult(WorldPacket& recvData)
{
    bool accepted = recvData.ReadBit();

    sPetBattleSystem->AnswerQueueProposal(GetPlayer(), accepted);
}

void WorldSession::SendPetBattleQueueStatus(uint32 joinTime, uint32 status, uint32 averageWaitTime, uint32 waitTime, std::vector<uint32> const& slotResults /*= {}*/)
{
    ObjectGuid guid = GetPlayer()->GetGUID();

    WorldPacket data(SMSG_PET_BATTLE_QUEUE_STATUS, 4 + 8 + 6 * 4 + slotResults.size() * 4);

    data.WriteBit(guid[7]);
    data.WriteBit(guid[2]);
    data.WriteBit(guid[6]);
    data.WriteBit(guid[1]);
    data.WriteBit(1);                                   // has average wait time
    data.WriteBit(guid[4]);
    data.WriteBits(slotResults.size(), 22);
    data.WriteBit(guid[0]);
    data.WriteBit(1);                                   // has wait time
    data.WriteBit(guid[3]);
    data.WriteBit(guid[5]);
    data.FlushBits();

    data.WriteByteSeq(guid[2]);
    data.WriteByteSeq(guid[4]);
    data << uint32(joinTime);                           // ticket time
    data.WriteByteSeq(guid[3]);
    data << uint32(status);
    data.WriteByteSeq(guid[6]);
    data << uint32(waitTime);
    data.WriteByteSeq(guid[1]);
    data << uint32(3);                                  // ticket type
    data.WriteByteSeq(guid[5]);
    data.WriteByteSeq(guid[7]);
    data << uint32(1);                                  // ticket id
    data.WriteByteSeq(guid[0]);

    for (uint32 result : slotResults)
        data << uint32(result);

    data << uint32(averageWaitTime);

    SendPacket(&data);
}

void WorldSession::SendPetBattleQueueProposeMatch()
{
    WorldPacket data(SMSG_PET_BATTLE_QUEUE_PROPOSE_MATCH, 0);
    SendPacket(&data);
}

void WorldSession::HandleBattlePetDelete(WorldPacket& recvData)
{
    TC_LOG_DEBUG("network", "WORLD: Received CMSG_BATTLE_PET_DELETE");

    ObjectGuid petEntry;

    petEntry[3] = recvData.ReadBit();
    petEntry[5] = recvData.ReadBit();
    petEntry[6] = recvData.ReadBit();
    petEntry[2] = recvData.ReadBit();
    petEntry[4] = recvData.ReadBit();
    petEntry[0] = recvData.ReadBit();
    petEntry[7] = recvData.ReadBit();
    petEntry[1] = recvData.ReadBit();

    recvData.ReadByteSeq(petEntry[4]);
    recvData.ReadByteSeq(petEntry[1]);
    recvData.ReadByteSeq(petEntry[5]);
    recvData.ReadByteSeq(petEntry[0]);
    recvData.ReadByteSeq(petEntry[7]);
    recvData.ReadByteSeq(petEntry[2]);
    recvData.ReadByteSeq(petEntry[3]);
    recvData.ReadByteSeq(petEntry[6]);

    BattlePetMgr& battlePetMgr = GetPlayer()->GetBattlePetMgr();

    BattlePet* battlePet = battlePetMgr.GetBattlePet(petEntry);
    if (!battlePet)
    {
        TC_LOG_DEBUG("network", "CMSG_BATTLE_PET_DELETE - Player %u tryed to release Battle Pet %lu which it doesn't own!",
            GetPlayer()->GetGUID().GetCounter(), (uint64)petEntry);
        return;
    }

    // the battle still uses its pets
    if (sPetBattleSystem->GetPlayerPetBattle(GetPlayer()->GetGUID()))
    {
        TC_LOG_DEBUG("network", "CMSG_BATTLE_PET_DELETE - Player %u tryed to release Battle Pet %lu during a pet battle!",
            GetPlayer()->GetGUID().GetCounter(), (uint64)petEntry);
        return;
    }

    // This is shit. I can't reverse it in the client code for now, so just trust to the client
    /*
    if (!HasBattlePetSpeciesFlag(battlePet->GetSpecies(), BATTLE_PET_FLAG_RELEASABLE))
    {
        TC_LOG_DEBUG("network", "CMSG_BATTLE_PET_DELETE - Player %u tryed to release Battle Pet %lu which isn't releasable!",
            GetPlayer()->GetGUID().GetCounter(), (uint64)petEntry);
        return;
    }
    */

    battlePetMgr.Delete(battlePet);
}

#define BATTLE_PET_MAX_DECLINED_NAMES 5

void WorldSession::HandleBattlePetModifyName(WorldPacket& recvData)
{
    // TODO: finish this...
    TC_LOG_DEBUG("network", "WORLD: Received CMSG_BATTLE_PET_MODIFY_NAME");

    ObjectGuid petEntry;
    uint8 nicknameLen;
    std::string nickname;
    bool hasDeclinedNames;

    uint8 declinedNameLen[BATTLE_PET_MAX_DECLINED_NAMES];
    std::string declinedNames[BATTLE_PET_MAX_DECLINED_NAMES];

    petEntry[5] = recvData.ReadBit();
    petEntry[7] = recvData.ReadBit();
    petEntry[3] = recvData.ReadBit();
    petEntry[0] = recvData.ReadBit();
    petEntry[6] = recvData.ReadBit();
    nicknameLen = recvData.ReadBits(7);
    petEntry[2] = recvData.ReadBit();
    petEntry[1] = recvData.ReadBit();
    hasDeclinedNames = recvData.ReadBit();
    petEntry[4] = recvData.ReadBit();

    if (hasDeclinedNames)
        for (uint8 i = 0; i < BATTLE_PET_MAX_DECLINED_NAMES; i++)
            declinedNameLen[i] = recvData.ReadBits(7);

    recvData.ReadByteSeq(petEntry[3]);
    recvData.ReadByteSeq(petEntry[0]);
    recvData.ReadByteSeq(petEntry[6]);
    recvData.ReadByteSeq(petEntry[1]);
    recvData.ReadByteSeq(petEntry[5]);
    recvData.ReadByteSeq(petEntry[2]);
    recvData.ReadByteSeq(petEntry[4]);
    recvData.ReadByteSeq(petEntry[7]);
    nickname = recvData.ReadString(nicknameLen);

    if (hasDeclinedNames)
        for (uint8 i = 0; i < BATTLE_PET_MAX_DECLINED_NAMES; i++)
            declinedNames[i] = recvData.ReadString(declinedNameLen[i]);

    BattlePetMgr& battlePetMgr = GetPlayer()->GetBattlePetMgr();

    BattlePet* battlePet = battlePetMgr.GetBattlePet(petEntry);
    if (!battlePet)
    {
        TC_LOG_DEBUG("network", "CMSG_BATTLE_PET_MODIFY_NAME - Player %u tryed to set the name for Battle Pet %lu which it doesn't own!",
            GetPlayer()->GetGUID().GetCounter(), (uint64)petEntry);
        return;
    }

    if (nickname.size() > BATTLE_PET_MAX_NAME_LENGTH)
    {
        TC_LOG_DEBUG("network", "CMSG_BATTLE_PET_MODIFY_NAME - Player %u tryed to set the name for Battle Pet %lu with an invalid length!",
            GetPlayer()->GetGUID().GetCounter(), (uint64)petEntry);
        return;
    }

    // TODO: check for invalid characters, ect...

    battlePet->SetNickname(nickname);
    battlePet->SetTimestamp((uint32)time(NULL));

    if (battlePetMgr.GetCurrentSummon())
        battlePetMgr.GetCurrentSummon()->SetUInt32Value(UNIT_FIELD_BATTLE_PET_COMPANION_NAME_TIMESTAMP, battlePet->GetTimestamp());
}

void WorldSession::HandleBattlePetQueryName(WorldPacket& recvData)
{
    TC_LOG_DEBUG("network", "WORLD: Received CMSG_BATTLE_PET_QUERY_NAME");

    ObjectGuid petEntry, petguid;

    petguid[2] = recvData.ReadBit();
    petEntry[6] = recvData.ReadBit();
    petEntry[3] = recvData.ReadBit();
    petguid[3] = recvData.ReadBit();
    petEntry[7] = recvData.ReadBit();
    petguid[4] = recvData.ReadBit();
    petguid[1] = recvData.ReadBit();
    petguid[0] = recvData.ReadBit();
    petEntry[0] = recvData.ReadBit();
    petguid[7] = recvData.ReadBit();
    petguid[5] = recvData.ReadBit();
    petguid[6] = recvData.ReadBit();
    petEntry[1] = recvData.ReadBit();
    petEntry[2] = recvData.ReadBit();
    petEntry[5] = recvData.ReadBit();
    petEntry[4] = recvData.ReadBit();

    recvData.ReadByteSeq(petguid[5]);
    recvData.ReadByteSeq(petEntry[1]);
    recvData.ReadByteSeq(petguid[0]);
    recvData.ReadByteSeq(petEntry[4]);
    recvData.ReadByteSeq(petguid[3]);
    recvData.ReadByteSeq(petEntry[3]);
    recvData.ReadByteSeq(petguid[1]);
    recvData.ReadByteSeq(petguid[6]);
    recvData.ReadByteSeq(petEntry[6]);
    recvData.ReadByteSeq(petEntry[0]);
    recvData.ReadByteSeq(petEntry[2]);
    recvData.ReadByteSeq(petguid[7]);
    recvData.ReadByteSeq(petguid[2]);
    recvData.ReadByteSeq(petEntry[7]);
    recvData.ReadByteSeq(petguid[4]);
    recvData.ReadByteSeq(petEntry[5]);

    Unit* tempUnit = ObjectAccessor::GetUnit(*GetPlayer(), petguid);
    if (!tempUnit)
    {
        TC_LOG_DEBUG("network", "CMSG_BATTLE_PET_QUERY_NAME - Player %u queried the name of Battle Pet %lu which doesnt't exist in world!",
            GetPlayer()->GetGUID().GetCounter(), (uint64)petEntry);
        return;
    }

    Unit* ownerUnit = tempUnit->ToTempSummon()->GetSummoner();
    if (!ownerUnit)
        return;

    BattlePetMgr& battlePetMgr = ownerUnit->ToPlayer()->GetBattlePetMgr();

    BattlePet* battlePet = battlePetMgr.GetBattlePet(battlePetMgr.GetCurrentSummonId());
    if (!battlePet)
        return;

    BattlePetSpeciesEntry const* speciesEntry = sBattlePetSpeciesStore.LookupEntry(battlePet->GetSpecies());

    WorldPacket data(SMSG_BATTLE_PET_QUERY_NAME_RESPONSE, 8 + 4 + 4 + 5 + battlePet->GetNickname().size());
    data << uint64(petEntry);
    data << uint32(battlePet->GetTimestamp());
    data << uint32(speciesEntry->NpcId);
    data.WriteBit(1);               // has names
    data.WriteBits(battlePet->GetNickname().size(), 8);

    // TODO: finish declined names
    for (uint8 i = 0; i < BATTLE_PET_MAX_DECLINED_NAMES; i++)
        data.WriteBits(0, 7);

    data.WriteBit(0);               // allowed?
    data.FlushBits();

    data.WriteString(battlePet->GetNickname());

    SendPacket(&data);
}

void WorldSession::HandleBattlePetRequestJournal(WorldPacket& recvData)
{
    TC_LOG_DEBUG("network", "WORLD: Received CMSG_BATTLE_PET_REQUEST_JOURNAL");

    GetPlayer()->GetBattlePetMgr().SendBattlePetJournal();
    GetPlayer()->GetBattlePetMgr().SendBattlePetTrapLevel();
}

void WorldSession::HandleBattlePetSetBattleSlot(WorldPacket& recvData)
{
    TC_LOG_DEBUG("network", "WORLD: Received CMSG_BATTLE_PET_SET_BATTLE_SLOT");

    uint8 slot;
    ObjectGuid petEntry;

    recvData >> slot;

    petEntry[4] = recvData.ReadBit();
    petEntry[6] = recvData.ReadBit();
    petEntry[5] = recvData.ReadBit();
    petEntry[7] = recvData.ReadBit();
    petEntry[3] = recvData.ReadBit();
    petEntry[1] = recvData.ReadBit();
    petEntry[0] = recvData.ReadBit();
    petEntry[2] = recvData.ReadBit();

    recvData.ReadByteSeq(petEntry[1]);
    recvData.ReadByteSeq(petEntry[3]);
    recvData.ReadByteSeq(petEntry[5]);
    recvData.ReadByteSeq(petEntry[0]);
    recvData.ReadByteSeq(petEntry[7]);
    recvData.ReadByteSeq(petEntry[6]);
    recvData.ReadByteSeq(petEntry[4]);
    recvData.ReadByteSeq(petEntry[2]);

    BattlePetMgr& battlePetMgr = GetPlayer()->GetBattlePetMgr();

    BattlePet* battlePet = battlePetMgr.GetBattlePet(petEntry);
    if (!battlePet)
    {
        TC_LOG_DEBUG("network", "CMSG_BATTLE_PET_SET_BATTLE_SLOT - Player %u tryed to add Battle Pet %lu to loadout which it doesn't own!",
            GetPlayer()->GetGUID().GetCounter(), (uint64)petEntry);
        return;
    }

    if (sPetBattleSystem->GetPlayerPetBattle(GetPlayer()->GetGUID()))
    {
        TC_LOG_DEBUG("network", "CMSG_BATTLE_PET_SET_BATTLE_SLOT - Player %u tryed to change slot %u during a pet battle!",
            GetPlayer()->GetGUID().GetCounter(), slot);
        return;
    }

    if (!battlePetMgr.HasLoadoutSlot(slot))
    {
        TC_LOG_DEBUG("network", "CMSG_BATTLE_PET_SET_BATTLE_SLOT - Player %u tryed to add Battle Pet %lu into slot %u which is locked!",
            GetPlayer()->GetGUID().GetCounter(), (uint64)petEntry, slot);
        return;
    }

    // this check is also done clientside
    if (HasBattlePetSpeciesFlag(battlePet->GetSpecies(), BATTLE_PET_FLAG_COMPANION))
    {
        TC_LOG_DEBUG("network", "CMSG_BATTLE_PET_SET_BATTLE_SLOT - Player %u tryed to add a compainion Battle Pet %lu into slot %u!",
            GetPlayer()->GetGUID().GetCounter(), (uint64)petEntry, slot);
        return;
    }

    // sever handles slot swapping, find source slot and replace it with the destination slot
    uint8 srcSlot = battlePetMgr.GetLoadoutSlotForBattlePet(petEntry);
    if (srcSlot != BATTLE_PET_LOADOUT_SLOT_NONE)
        battlePetMgr.SetLoadoutSlot(srcSlot, battlePetMgr.GetLoadoutSlot(slot), true);

    battlePetMgr.SetLoadoutSlot(slot, petEntry, true);
}

enum BattlePetFlagModes
{
    BATTLE_PET_FLAG_MODE_UNSET       = 0,
    BATTLE_PET_FLAG_MODE_SET         = 3
};

void WorldSession::HandleBattlePetSetFlags(WorldPacket& recvData)
{
    TC_LOG_DEBUG("network", "WORLD: Received CMSG_BATTLE_PET_SET_FLAGS");

    ObjectGuid petEntry;
    uint32 flag;

    recvData >> flag;

    petEntry[5] = recvData.ReadBit();
    petEntry[2] = recvData.ReadBit();
    uint8 mode = recvData.ReadBits(2);
    petEntry[1] = recvData.ReadBit();
    petEntry[4] = recvData.ReadBit();
    petEntry[6] = recvData.ReadBit();
    petEntry[3] = recvData.ReadBit();
    petEntry[7] = recvData.ReadBit();
    petEntry[0] = recvData.ReadBit();

    recvData.ReadByteSeq(petEntry[4]);
    recvData.ReadByteSeq(petEntry[0]);
    recvData.ReadByteSeq(petEntry[7]);
    recvData.ReadByteSeq(petEntry[3]);
    recvData.ReadByteSeq(petEntry[1]);
    recvData.ReadByteSeq(petEntry[6]);
    recvData.ReadByteSeq(petEntry[2]);
    recvData.ReadByteSeq(petEntry[5]);

    BattlePet* battlePet = GetPlayer()->GetBattlePetMgr().GetBattlePet(petEntry);
    if (!battlePet)
    {
        TC_LOG_DEBUG("network", "CMSG_BATTLE_PET_SET_FLAGS - Player %u tryed to set the flags for Battle Pet %lu which it doesn't own!",
            GetPlayer()->GetGUID().GetCounter(), (uint64)petEntry);
        return;
    }

    // list of flags the client can currently change
    if (flag != BATTLE_PET_JOURNAL_FLAG_FAVORITES
        && flag != BATTLE_PET_JOURNAL_FLAG_ABILITY_1
        && flag != BATTLE_PET_JOURNAL_FLAG_ABILITY_2
        && flag != BATTLE_PET_JOURNAL_FLAG_ABILITY_3)
    {
        TC_LOG_DEBUG("network", "CMSG_BATTLE_PET_SET_FLAGS - Player %u tryed to set an invalid Battle Pet flag %u!",
            GetPlayer()->GetGUID().GetCounter(), flag);
        return;
    }

    // TODO: check if Battle Pet is correct level for ability

    switch (mode)
    {
        case BATTLE_PET_FLAG_MODE_SET:
            battlePet->SetFlag(flag);
            break;
        case BATTLE_PET_FLAG_MODE_UNSET:
            battlePet->UnSetFlag(flag);
            break;
    }
}

void WorldSession::HandleBattlePetSummonCompanion(WorldPacket& recvData)
{
    TC_LOG_DEBUG("network", "WORLD: Received CMSG_BATTLE_PET_SUMMON_COMPANION");

    ObjectGuid petEntry;

    petEntry[3] = recvData.ReadBit();
    petEntry[2] = recvData.ReadBit();
    petEntry[5] = recvData.ReadBit();
    petEntry[0] = recvData.ReadBit();
    petEntry[7] = recvData.ReadBit();
    petEntry[1] = recvData.ReadBit();
    petEntry[6] = recvData.ReadBit();
    petEntry[4] = recvData.ReadBit();

    recvData.ReadByteSeq(petEntry[6]);
    recvData.ReadByteSeq(petEntry[7]);
    recvData.ReadByteSeq(petEntry[3]);
    recvData.ReadByteSeq(petEntry[5]);
    recvData.ReadByteSeq(petEntry[0]);
    recvData.ReadByteSeq(petEntry[4]);
    recvData.ReadByteSeq(petEntry[1]);
    recvData.ReadByteSeq(petEntry[2]);

    Player* player = GetPlayer();
    BattlePetMgr& battlePetMgr = player->GetBattlePetMgr();

    BattlePet* battlePet = battlePetMgr.GetBattlePet(petEntry);
    if (!battlePet)
    {
        TC_LOG_DEBUG("network", "CMSG_SUMMON_BATTLE_PET_COMPANION - Player %u tryed to summon battle pet companion %lu which it doesn't own!",
            player->GetGUID().GetCounter(), (uint64)petEntry);
        return;
    }

    if (!battlePet->GetCurrentHealth())
    {
        TC_LOG_DEBUG("network", "CMSG_SUMMON_BATTLE_PET_COMPANION - Player %u tryed to summon battle pet companion %lu which is dead!",
            player->GetGUID().GetCounter(), (uint64)petEntry);
        return;
    }

    if (battlePetMgr.GetCurrentSummonId() == petEntry)
        battlePetMgr.UnSummonCurrentBattlePet(false);
    else
    {
        if (uint32 summonSpell = db2::GetBattlePetSummonSpell(battlePet->GetSpecies()))
        {
            battlePetMgr.UnSummonCurrentBattlePet(false);
            battlePetMgr.SetCurrentSummonId(petEntry);
            player->CastSpell(player, summonSpell, true);
        }
    }
}

void WorldSession::HandleBattlePetCage(WorldPacket& recvData)
{
    ObjectGuid petEntry;
    petEntry[5] = recvData.ReadBit();
    petEntry[1] = recvData.ReadBit();
    petEntry[4] = recvData.ReadBit();
    petEntry[3] = recvData.ReadBit();
    petEntry[0] = recvData.ReadBit();
    petEntry[6] = recvData.ReadBit();
    petEntry[2] = recvData.ReadBit();
    petEntry[7] = recvData.ReadBit();
    recvData.ReadByteSeq(petEntry[5]);
    recvData.ReadByteSeq(petEntry[4]);
    recvData.ReadByteSeq(petEntry[2]);
    recvData.ReadByteSeq(petEntry[7]);
    recvData.ReadByteSeq(petEntry[1]);
    recvData.ReadByteSeq(petEntry[3]);
    recvData.ReadByteSeq(petEntry[6]);
    recvData.ReadByteSeq(petEntry[0]);

    GetPlayer()->GetBattlePetMgr().CageBattlePet(petEntry);
}

void WorldSession::HandleBattlePetLearn(WorldPacket& recvData)
{
    ObjectGuid itemGuid;
    itemGuid[7] = recvData.ReadBit();
    itemGuid[1] = recvData.ReadBit();
    itemGuid[0] = recvData.ReadBit();
    itemGuid[5] = recvData.ReadBit();
    itemGuid[4] = recvData.ReadBit();
    itemGuid[2] = recvData.ReadBit();
    itemGuid[3] = recvData.ReadBit();
    itemGuid[6] = recvData.ReadBit();
    recvData.ReadByteSeq(itemGuid[2]);
    recvData.ReadByteSeq(itemGuid[3]);
    recvData.ReadByteSeq(itemGuid[4]);
    recvData.ReadByteSeq(itemGuid[1]);
    recvData.ReadByteSeq(itemGuid[5]);
    recvData.ReadByteSeq(itemGuid[7]);
    recvData.ReadByteSeq(itemGuid[0]);
    recvData.ReadByteSeq(itemGuid[6]);

    Item* item = GetPlayer()->GetItemByGuid(itemGuid);
    if (!item)
    {
        TC_LOG_ERROR("network", "WorldSession::HandleBattlePetLearn - Player %u tryed to learn pet from non existing item: " UI64FMTD, GetPlayer()->GetGUID().GetCounter(), (uint64)itemGuid);
        return;
    }

    uint32 learnSpell = item->GetTemplate()->Spells[1].SpellId;
    if (!learnSpell)
    {
        TC_LOG_ERROR("network", "WorldSession::HandleBattlePetLearn - Player %u tryed to learn pet from wrong item: %u", GetPlayer()->GetGUID().GetCounter(), item->GetEntry());
        return;
    }

    uint32 species = db2::GetBattlePetSpeciesFromSpell(learnSpell);
    if (!species)
        return;

    if (!GetPlayer()->GetBattlePetMgr().CanStoreBattlePet(species))
        return;

    GetPlayer()->GetBattlePetMgr().Create(species);

    uint32 count = 1;
    GetPlayer()->DestroyItemCount(item, count, true);
}

void WorldSession::HandlePetBattleInput(WorldPacket& recvData)
{
    bool hasAbilityId = !recvData.ReadBit();
    bool hasNewFrontPet = !recvData.ReadBit();
    bool hasUnk19 = !recvData.ReadBit();
    bool hasIgnoreAbandonPenalty = recvData.ReadBit();
    bool hasUnk18 = !recvData.ReadBit();
    bool hasRound = !recvData.ReadBit();
    bool hasMoveType = !recvData.ReadBit();

    uint32 abilityId = 0;
    uint8 newFrontPet = 0;
    uint8 unk19 = 0;
    uint8 unk18 = 0;
    uint32 round = 0;
    uint8 moveType = 0;

    if (hasMoveType)
        recvData >> moveType;
    if (hasUnk19)
        recvData >> unk19;
    if (hasRound)
        recvData >> round;
    if (hasUnk18)
        recvData >> unk18;
    if (hasAbilityId)
        recvData >> abilityId;
    if (hasNewFrontPet)
        recvData >> newFrontPet;

    // make sure player is in a pet battle
    auto petBattle = sPetBattleSystem->GetPlayerPetBattle(_player->GetGUID());
    if (!petBattle)
    {
        TC_LOG_DEBUG("network", "CMSG_PET_BATTLE_INPUT - Player %u(%s) tried to make a pet battle move while not in battle!",
            GetPlayer()->GetGUID().GetCounter(), GetPlayer()->GetName().c_str());

        // the client still shows a battle, let it leave
        SendPetBattleFinished();
        return;
    }

    // giving up is possible at any time
    if (hasMoveType && moveType == PET_BATTLE_MOVE_TYPE_REQUEST_LEAVE)
    {
        sPetBattleSystem->ForfietBattle(GetPlayer()->GetGUID());
        return;
    }

    // make sure the pet battle is in progress
    if (petBattle->GetState() != PetBattleState::InProgress)
    {
        TC_LOG_DEBUG("network", "CMSG_PET_BATTLE_INPUT - Player %u(%s) tried to make a move in a pet battle that isn't in progress!",
            GetPlayer()->GetGUID().GetCounter(), GetPlayer()->GetName().c_str());
        return;
    }

    if (hasAbilityId)
    {
        // make sure ability is valid
        if (!sBattlePetAbilityStore.LookupEntry(abilityId))
        {
            TC_LOG_DEBUG("network", "CMSG_PET_BATTLE_INPUT - Player %u(%s) tried use an invalid battle pet ability %u!",
                GetPlayer()->GetGUID().GetCounter(), GetPlayer()->GetName().c_str(), abilityId);
            return;
        }
    }

    if (hasNewFrontPet)
    {
        // make sure active pet is valid, both teams count their own pets from 0
        if (newFrontPet >= PET_BATTLE_MAX_TEAM_PETS)
        {
            TC_LOG_DEBUG("network", "CMSG_PET_BATTLE_INPUT - Player %u(%s) tried to switch to invalid front pet %u!",
                GetPlayer()->GetGUID().GetCounter(), GetPlayer()->GetName().c_str(), newFrontPet);
            return;
        }
    }

    auto team = petBattle->GetTeam(_player->GetGUID());
    ASSERT(team);

    // make sure players team hasn't already made a move this round
    if (team->IsReady())
    {
        TC_LOG_DEBUG("network", "CMSG_PET_BATTLE_INPUT - Player %u(%s) tried use an invalid battle pet ability %u!",
            GetPlayer()->GetGUID().GetCounter(), GetPlayer()->GetName().c_str(), abilityId);
        return;
    }

    // make sure new active pet is valid
    BattlePet* battlePet = nullptr;
    if (hasNewFrontPet)
    {
        battlePet = team->GetPet(newFrontPet);
        if (!battlePet)
        {
            TC_LOG_DEBUG("network", "CMSG_PET_BATTLE_INPUT - Player %u(%s) tried to swap to invalid team battle pet %u!",
                GetPlayer()->GetGUID().GetCounter(), GetPlayer()->GetName().c_str(), newFrontPet);
            return;
        }
    }

    // make sure move type is valid
    if (moveType >= PET_BATTLE_MOVE_MAX)
    {
        TC_LOG_DEBUG("network", "CMSG_PET_BATTLE_INPUT - Player %u(%s) tried to do invalid move %u!",
            GetPlayer()->GetGUID().GetCounter(), GetPlayer()->GetName().c_str(), moveType);
        return;
    }

    // the result is already shown at this point, there is no move to make
    if (moveType == PET_BATTLE_MOVE_TYPE_LEAVE_PETBATTLE)
        return;

    team->SetPendingMove(moveType, abilityId, battlePet);
}

void WorldSession::HandlePetBattleRequestWild(WorldPacket& recvData)
{
    if (!sWorld->getBoolConfig(CONFIG_PET_BATTLES_ENABLED))
    {
        ChatHandler(this).SendSysMessage("Pet battles are disabled");
        recvData.rfinish();
        return;
    }

    PetBattleRequest petBattleRequest;

    ObjectGuid guid;

    for (uint8 i = 0; i < PET_BATTLE_MAX_TEAMS; i++)
        recvData >> petBattleRequest.TeamPositions[i].x >> petBattleRequest.TeamPositions[i].z >> petBattleRequest.TeamPositions[i].y;

    recvData >> petBattleRequest.BattleOrigin.z >> petBattleRequest.BattleOrigin.y >> petBattleRequest.BattleOrigin.x;

    guid[0] = recvData.ReadBit();
    bool hasBattleFacing = !recvData.ReadBit();
    guid[6] = recvData.ReadBit();
    guid[3] = recvData.ReadBit();
    guid[5] = recvData.ReadBit();
    guid[2] = recvData.ReadBit();
    guid[7] = recvData.ReadBit();
    guid[1] = recvData.ReadBit();
    guid[4] = recvData.ReadBit();

    bool hasLocationResult = !recvData.ReadBit();

    recvData.ReadByteSeq(guid[3]);
    recvData.ReadByteSeq(guid[6]);
    recvData.ReadByteSeq(guid[5]);
    recvData.ReadByteSeq(guid[2]);
    recvData.ReadByteSeq(guid[7]);
    recvData.ReadByteSeq(guid[1]);
    recvData.ReadByteSeq(guid[0]);
    recvData.ReadByteSeq(guid[4]);

    petBattleRequest.OpponentGuid = guid;

    if (hasBattleFacing)
        recvData >> petBattleRequest.BattleFacing;

    if (hasLocationResult)
        recvData >> petBattleRequest.LocationResult;

    sPetBattleSystem->StartWildBattle(GetPlayer(), petBattleRequest);
}

void WorldSession::HandlePetBattleRequestPvp(WorldPacket& recvData)
{
    if (!sWorld->getBoolConfig(CONFIG_PET_BATTLES_ENABLED))
    {
        ChatHandler(this).SendSysMessage("Pet battles are disabled");
        recvData.rfinish();
        return;
    }

    PetBattleRequest petBattleRequest;

    ObjectGuid guid;

    recvData >> petBattleRequest.BattleOrigin.z;
    for (uint8 i = 0; i < PET_BATTLE_MAX_TEAMS; i++)
        recvData >> petBattleRequest.TeamPositions[i].z >> petBattleRequest.TeamPositions[i].x >> petBattleRequest.TeamPositions[i].y;
    recvData >> petBattleRequest.BattleOrigin.y >> petBattleRequest.BattleOrigin.x;

    guid[1] = recvData.ReadBit();
    bool hasBattleFacing = !recvData.ReadBit();
    guid[2] = recvData.ReadBit();
    guid[3] = recvData.ReadBit();
    bool hasLocationResult = !recvData.ReadBit();
    guid[4] = recvData.ReadBit();
    guid[0] = recvData.ReadBit();
    guid[5] = recvData.ReadBit();
    guid[7] = recvData.ReadBit();
    guid[6] = recvData.ReadBit();

    recvData.ReadByteSeq(guid[3]);
    recvData.ReadByteSeq(guid[0]);
    recvData.ReadByteSeq(guid[4]);
    recvData.ReadByteSeq(guid[2]);
    recvData.ReadByteSeq(guid[6]);
    recvData.ReadByteSeq(guid[5]);
    recvData.ReadByteSeq(guid[7]);
    recvData.ReadByteSeq(guid[1]);

    petBattleRequest.OpponentGuid = guid;

    if (hasBattleFacing)
        recvData >> petBattleRequest.BattleFacing;

    if (hasLocationResult)
        recvData >> petBattleRequest.LocationResult;

    sPetBattleSystem->RequestDuel(GetPlayer(), petBattleRequest);
}

// Answer to a challenge. The challenger also sends it to take the challenge back.
void WorldSession::HandlePetBattleRequestUpdate(WorldPacket& recvData)
{
    ObjectGuid guid;

    guid[4] = recvData.ReadBit();
    guid[6] = recvData.ReadBit();
    guid[7] = recvData.ReadBit();
    guid[5] = recvData.ReadBit();
    bool canceled = recvData.ReadBit();
    guid[0] = recvData.ReadBit();
    guid[2] = recvData.ReadBit();
    guid[1] = recvData.ReadBit();
    guid[3] = recvData.ReadBit();

    recvData.ReadByteSeq(guid[7]);
    recvData.ReadByteSeq(guid[1]);
    recvData.ReadByteSeq(guid[0]);
    recvData.ReadByteSeq(guid[5]);
    recvData.ReadByteSeq(guid[6]);
    recvData.ReadByteSeq(guid[2]);
    recvData.ReadByteSeq(guid[4]);
    recvData.ReadByteSeq(guid[3]);

    sPetBattleSystem->AnswerDuel(GetPlayer(), guid, canceled);
}

void WorldSession::HandlePetBattleSetFrontPet(WorldPacket& recvData)
{
    // This packets is sended in to cases:
    // 1) Right after initial setup to set active pet even if this is pve and front pet can't be chosen
    // 2) Whn active pet is dead, to make replacement

    uint8 petNum = recvData.read<uint8>();

    PetBattle* battle = sPetBattleSystem->GetPlayerPetBattle(_player->GetGUID());
    if (!battle)
    {
        TC_LOG_ERROR("network", "CMSG_PET_BATTLE_SET_FRONT_PET Player %u doesn't in a pet battle", GetPlayer()->GetGUID().GetCounter());
        return;
    }

    PetBattleTeam* team = battle->GetTeam(GetPlayer()->GetGUID());
    ASSERT(team);

    BattlePet* pet = team->GetPet(petNum);
    if (!pet)
    {
        TC_LOG_ERROR("network", "CMSG_PET_BATTLE_SET_FRONT_PET Player %u sent invalid pet number %u", GetPlayer()->GetGUID().GetCounter(), petNum);
        return;
    }

    if (!pet->IsAlive())
    {
        TC_LOG_ERROR("network", "CMSG_PET_BATTLE_SET_FRONT_PET Player %u wants to send in dead pet %u", GetPlayer()->GetGUID().GetCounter(), petNum);
        return;
    }

    switch (battle->GetState())
    {
        case PetBattleState::WaitingForFrontPets:
            if (!team->IsReady())
                team->SelectFrontPet(pet);
            break;
        case PetBattleState::WaitingForReplacements:
            battle->ReplaceDeadPet(team, pet);
            break;
        default:
            TC_LOG_DEBUG("network", "CMSG_PET_BATTLE_SET_FRONT_PET Player %u can't choose a front pet now", GetPlayer()->GetGUID().GetCounter());
            break;
    }
}

// The client has shown the result of the battle and wants to leave it. The battle itself is already gone at this point.
void WorldSession::HandlePetBattleFinalNotify(WorldPacket& /*recvData*/)
{
    SendPetBattleFinished();

    // the player has seen the result of a queued battle
    sPetBattleSystem->ReturnPlayer(GetPlayer());
}

void WorldSession::SendPetBattleFinished()
{
    WorldPacket data(SMSG_PET_BATTLE_FINISHED, 0);
    SendPacket(&data);
}

void WorldSession::SendPetBattleChallenge(ObjectGuid challenger, PetBattleRequest const& request)
{
    WorldPacket data(SMSG_PET_BATTLE_PVP_CHALLENGE, 2 + 8 + 2 * 12 + 12 + 4 + 4);

    data.WriteBit(challenger[4]);
    data.WriteBit(0);                                   // !has location result
    data.WriteBit(challenger[6]);
    data.WriteBit(challenger[0]);
    data.WriteBit(challenger[7]);
    data.WriteBit(challenger[1]);
    data.WriteBit(0);                                   // !has battle facing
    data.WriteBit(challenger[5]);
    data.WriteBit(challenger[2]);
    data.WriteBit(challenger[3]);
    data.FlushBits();

    for (uint8 i = 0; i < PET_BATTLE_MAX_TEAMS; i++)
        data << request.TeamPositions[i].x << request.TeamPositions[i].y << request.TeamPositions[i].z;

    data.WriteByteSeq(challenger[4]);
    data.WriteByteSeq(challenger[0]);
    data << uint32(request.LocationResult);
    data << float(request.BattleOrigin.z);
    data << float(request.BattleFacing);
    data << float(request.BattleOrigin.y);
    data.WriteByteSeq(challenger[1]);
    data << float(request.BattleOrigin.x);
    data.WriteByteSeq(challenger[6]);
    data.WriteByteSeq(challenger[7]);
    data.WriteByteSeq(challenger[3]);
    data.WriteByteSeq(challenger[2]);
    data.WriteByteSeq(challenger[5]);

    SendPacket(&data);
}

void WorldSession::SendPetBattleRequestFailed(uint8 reason)
{
    WorldPacket data(SMSG_PET_BATTLE_REQUEST_FAILED, 2);
    data.WriteBit(0);
    data << uint8(reason);
    SendPacket(&data);
}
