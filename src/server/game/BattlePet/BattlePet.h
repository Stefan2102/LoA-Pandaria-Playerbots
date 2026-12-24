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

#ifndef BATTLE_PET_H
#define BATTLE_PET_H

#include "Common.h"
#include "BattlePetAbilityEffect.h"
#include "BattlePetAura.h"

class Player;
class PetBattle;

enum
{
    BATTLE_PET_MAX_LEVEL        = 25,
    BATTLE_PET_MAX_NAME_LENGTH  = 16,
    BATTLE_PET_MAX_ABILITIES    = 3,

    // 3-12:  Male
    // 13-22: Female
    BATTLE_PET_MAX_BREED        = 22,

    BATTLE_PET_MAX_MAIN_STATES  = 3,
};

// names from 'BattlePetState.db2'
enum BattlePetStates
{
    BATTLE_PET_STATE_IS_DEAD                            = 1,
    BATTLE_PET_STATE_MAX_HEALTH_BONUS                   = 2,
    BATTLE_PET_STATE_START_HEALTH                       = 3,
    BATTLE_PET_STATE_START_LEVEL                        = 17,
    BATTLE_PET_STATE_STAT_POWER                         = 18,
    BATTLE_PET_STATE_STAT_STAMINA                       = 19,
    BATTLE_PET_STATE_STAT_SPEED                         = 20,
    BATTLE_PET_STATE_MECHANIC_POISONED                  = 21,
    BATTLE_PET_STATE_MECHANIC_STUNNED                   = 22,
    BATTLE_PET_STATE_MOD_DAMAGE_DEALT_PCT               = 23,
    BATTLE_PET_STATE_MOD_DAMAGE_TAKEN_PCT               = 24,
    BATTLE_PET_STATE_MOD_SPEED_PERCENT                  = 25,
    BATTLE_PET_STATE_RAMPING_DAMAGE_ID                  = 26,
    BATTLE_PET_STATE_RAMPING_DAMAGE_USES                = 27,
    BATTLE_PET_STATE_CONDITION_WAS_DAMAGED_THIS_ROUND   = 28,
    BATTLE_PET_STATE_UNTARGETABLE                       = 29,
    BATTLE_PET_STATE_UNDERGROUND                        = 30,
    BATTLE_PET_STATE_LAST_HIT_TAKEN                     = 31,
    BATTLE_PET_STATE_LAST_HIT_DEALT                     = 32,
    BATTLE_PET_STATE_MECHANIC_FLYING                    = 33,
    BATTLE_PET_STATE_MECHANIC_BURNING                   = 34,
    BATTLE_PET_STATE_TURN_LOCK                          = 35,
    BATTLE_PET_STATE_SWAP_OUT_LOCK                      = 36,
    BATTLE_PET_STATE_STAT_CRITICAL_CHANCE               = 40,
    BATTLE_PET_STATE_STAT_ACCURACY                      = 41,
    BATTLE_PET_STATE_PASSIVE_CRITTER                    = 42,
    BATTLE_PET_STATE_PASSIVE_BEAST                      = 43,
    BATTLE_PET_STATE_PASSIVE_HUMANOID                   = 44,
    BATTLE_PET_STATE_PASSIVE_FLYING                     = 45,
    BATTLE_PET_STATE_PASSIVE_DRAGON                     = 46,
    BATTLE_PET_STATE_PASSIVE_ELEMENTAL                  = 47,
    BATTLE_PET_STATE_PASSIVE_MECHANICAL                 = 48,
    BATTLE_PET_STATE_PASSIVE_MAGIC                      = 49,
    BATTLE_PET_STATE_PASSIVE_UNDEAD                     = 50,
    BATTLE_PET_STATE_PASSIVE_AQUATIC                    = 51,
    BATTLE_PET_STATE_MECHANIC_CHILLED                   = 52,
    BATTLE_PET_STATE_MECHANIC_WEBBED                    = 64,
    BATTLE_PET_STATE_MOD_HEALING_DEALT_PCT              = 65,
    BATTLE_PET_STATE_MOD_HEALING_TAKEN_PCT              = 66,
    BATTLE_PET_STATE_MECHANIC_INVISIBLE                 = 67,
    BATTLE_PET_STATE_UNKILLABLE                         = 68,
    BATTLE_PET_STATE_IS_OBJECT                          = 69,
    BATTLE_PET_STATE_ADD_FLAT_DAMAGE_TAKEN              = 71,
    BATTLE_PET_STATE_ADD_FLAT_DAMAGE_DEALT              = 72,
    BATTLE_PET_STATE_STAT_DODGE                         = 73,
    BATTLE_PET_STATE_BLOCKED_ATTACKS                    = 74,
    BATTLE_PET_STATE_BLOCKING_ABILITY                   = 75,
    BATTLE_PET_STATE_MECHANIC_BLEEDING                  = 77,
    BATTLE_PET_STATE_MECHANIC_BLIND                     = 82,
    BATTLE_PET_STATE_MOD_PET_TYPE_DAMAGE_DEALT_PCT      = 87,
    BATTLE_PET_STATE_MOD_PET_TYPE_DAMAGE_TAKEN_PCT      = 88,
    BATTLE_PET_STATE_MOD_PET_TYPE_ID                    = 89,
    BATTLE_PET_STATE_INTERNAL_CAPTURE_BOOST             = 90,
    BATTLE_PET_STATE_INTERNAL_EFFECT_SUCCEEDED          = 91,
    BATTLE_PET_STATE_SWAP_IN_LOCK                       = 98,
    BATTLE_PET_STATE_MAX_HEALTH_PCT                     = 99,
    BATTLE_PET_STATE_HAS_CORPSE                         = 120,    // until another pet consumes it
    BATTLE_PET_STATE_BLOCKS_OWN_ATTACKS                 = 123,
    BATTLE_PET_STATE_CONDITION_DID_DAMAGE_THIS_ROUND    = 127,
    BATTLE_PET_STATE_MECHANIC_BOMB                      = 136,
    BATTLE_PET_STATE_LAST_HEALTH_BEFORE_DEATH           = 145,
    BATTLE_PET_STATE_RESILITANT                         = 149,

    BATTLE_PET_MAX_STATES                               = 177,
};

// states that stop a pet from acting or leaving, some pets are immune to them
inline bool IsBattlePetControlState(uint32 state)
{
    return state == BATTLE_PET_STATE_MECHANIC_STUNNED || state == BATTLE_PET_STATE_TURN_LOCK || state == BATTLE_PET_STATE_MECHANIC_WEBBED;
}

// abilities that are cast or applied by the battle itself
enum BattlePetInternalAbilities
{
    BATTLE_PET_ABILITY_BEAST                            = 237,
    BATTLE_PET_ABILITY_FLYING                           = 239,
    BATTLE_PET_ABILITY_ELEMENTAL                        = 241,
    BATTLE_PET_ABILITY_UNDEAD                           = 242,
    BATTLE_PET_ABILITY_DRAGONKIN                        = 245,
    BATTLE_PET_ABILITY_INITIALISE                       = 291,
    BATTLE_PET_ABILITY_FAILSAFE                         = 723,
    BATTLE_PET_ABILITY_DAMNED                           = 724,
    BATTLE_PET_ABILITY_RECOVERY                         = 726,
    BATTLE_PET_ABILITY_ELITE                            = 956
};

enum BattlePetFamily
{
    BATTLE_PET_FAMILY_HUMANOID         = 0,
    BATTLE_PET_FAMILY_DRAGONKIN        = 1,
    BATTLE_PET_FAMILY_FLYING           = 2,
    BATTLE_PET_FAMILY_UNDEAD           = 3,
    BATTLE_PET_FAMILY_CRITTER          = 4,
    BATTLE_PET_FAMILY_MAGIC            = 5,
    BATTLE_PET_FAMILY_ELEMENTAL        = 6,
    BATTLE_PET_FAMILY_BEAST            = 7,
    BATTLE_PET_FAMILY_AQUATIC          = 8,
    BATTLE_PET_FAMILY_MECHANICAL       = 9,
    BATTLE_PET_FAMILY_COUNT
};

enum BattlePetDbState
{
    BATTLE_PET_DB_STATE_NONE            = 0,
    BATTLE_PET_DB_STATE_DELETE          = 1,
    BATTLE_PET_DB_STATE_SAVE            = 2
};

enum PetBattleTeamIndex
{
    PET_BATTLE_TEAM_CHALLANGER          = 0,
    PET_BATTLE_TEAM_OPPONENT            = 1,
    PET_BATTLE_MAX_TEAMS                = 2,
};

struct BattlePetAbility
{
    uint32 AbilityId;
    int16 Cooldown;                                     // rounds until it can be used again, -1 if the client knows that there is none
    uint16 Lockdown;                                    // NYI
};

class BattlePet
{
public:
    // new battle pet
    BattlePet(uint64 id, uint32 speciesId, uint8 family, uint8 level, uint8 quality, uint8 breedId, Player* owner = nullptr)
        : m_id(id), m_species(speciesId), m_family(family), m_breed(breedId), m_nickname(""), m_timestamp(0), m_level(level), m_xp(0), m_curHealth(0),
        m_quality(quality), m_flags(0), m_dbState(BATTLE_PET_DB_STATE_SAVE),
        m_owner(owner) { Initialise(true); }

    // load from database
    BattlePet(uint64 id, uint32 speciesId, uint8 family, std::string nickname, uint32 timestamp,
        uint8 level, uint16 xp, uint16 curHealth, uint8 quality, uint8 breedId, uint16 flags, Player* owner)
        : m_id(id), m_species(speciesId), m_family(family), m_nickname(nickname), m_timestamp(timestamp), m_level(level), m_xp(xp), m_curHealth(curHealth),
         m_quality(quality), m_breed(breedId), m_flags(flags), m_dbState(BATTLE_PET_DB_STATE_NONE),
         m_owner(owner) { Initialise(false); }

    ~BattlePet();

    void Initialise(bool newBattlePet);
    void InitialiseStates(bool newBattlePet);

    Player* GetOwner() const { return m_owner; }
    ObjectGuid GetId() const { return m_id; }
    uint32 GetSpecies() const { return m_species; }
    uint8 GetFamilty() const { return m_family; }
    std::string GetNickname() const { return m_nickname; }
    uint32 GetTimestamp() const { return m_timestamp; }
    uint8 GetLevel() const { return m_level; }
    uint16 GetXp() const { return m_xp; }
    uint16 GetCurrentHealth() const { return m_curHealth; }
    uint16 GetMaxHealth() const;
    uint16 GetPower() const;
    uint16 GetSpeed() const;
    uint8 GetQuality() const { return m_quality; }
    uint8 GetBreed() const { return m_breed; }

    uint32 GetNpc() const { return m_npc; }
    uint32 GetDisplayId() const { return m_displayId; }

    void SetCurrentHealth(uint32 health);
    void SetNickname(std::string nickname);
    void SetTimestamp(uint32 timestamp) { m_timestamp = timestamp; }
    void GiveXP(uint32 xp);
    void SetLevel(uint8 level);

    uint8 GetDbState() const { return m_dbState; }
    void SetDbState(uint8 state) { m_dbState = state; }

    uint8 GetFlags() const { return m_flags; }
    bool HasFlag(uint16 flag) const { return (m_flags & flag) != 0; }
    void SetFlag(uint16 flag);
    void UnSetFlag(uint16 flag);

// -------------------------------------------------------------------------------

    void InitialiseAbilities(bool wild = false);

    void SetBattleInfo(PetBattle* petBattle, PetBattleTeamIndex teamIndex, int8 globalPetId);
    void LeaveBattle();

    int8 GetGlobalIndex() { return m_globalIndex; }
    PetBattleTeamIndex GetTeamIndex() { return m_teamIndex; }
    uint16 GetOldLevel() const { return m_oldLevel; }
    bool HasGainedXP() const { return m_level != m_oldLevel || m_xp != m_oldXp; }

    void CalculateStats(bool currentHealth = false);
    bool IsMainStatState(uint32 state) { return state == BATTLE_PET_STATE_STAT_POWER || state == BATTLE_PET_STATE_STAT_STAMINA || state == BATTLE_PET_STATE_STAT_SPEED; }

    bool IsAlive() const { return States[BATTLE_PET_STATE_IS_DEAD] == 0; }
    bool CanAct() const { return !States[BATTLE_PET_STATE_TURN_LOCK] && !States[BATTLE_PET_STATE_MECHANIC_STUNNED]; }

    typedef std::unique_ptr<BattlePetAbility> Ability;
    std::array<Ability, BATTLE_PET_MAX_ABILITIES> Abilities;

    std::array<int32, BATTLE_PET_MAX_STATES> States;

// -------------------------------------------------------------------------------

private:
    Player* m_owner;
    ObjectGuid m_id;
    std::string m_nickname;
    uint32 m_timestamp;
    uint32 m_species;
    uint8  m_family;
    uint8  m_level;
    uint16 m_xp = 0;
    uint16 m_curHealth = 0;
    uint16 m_maxHealth = 0;
    uint16 m_power = 0;
    uint16 m_speed = 0;
    uint8  m_quality;
    uint8  m_breed;
    uint16 m_flags;
    uint8  m_dbState;

    PetBattle* m_petBattle = nullptr;                               // only set during a battle
    int8  m_globalIndex = 0;
    PetBattleTeamIndex m_teamIndex = PET_BATTLE_TEAM_CHALLANGER;

    uint32 m_npc = 0;
    uint32 m_displayId = 0;
    uint16 m_oldLevel = 0;                                          // before the battle
    uint16 m_oldXp = 0;

    std::array<int32, BATTLE_PET_MAX_MAIN_STATES> m_mainStates;     // used to calculate stats on levelup
};

#endif
