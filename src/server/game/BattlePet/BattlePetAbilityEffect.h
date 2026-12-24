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

#ifndef BATTLE_PET_ABILITY_EFFECT_H
#define BATTLE_PET_ABILITY_EFFECT_H

#include "DB2Structure.h"

class PetBattle;
class BattlePet;

// Everything in a battle that can have states and auras is addressed by an index.
enum PetBattleObjectIndex : int8
{
    PET_BATTLE_OBJECT_NONE              = -1,
    PET_BATTLE_OBJECT_FIRST_PET         = 0,    // 0-2 are the pets of the challenger, 3-5 the pets of the opponent
    PET_BATTLE_OBJECT_MAX_PETS          = 6,
    PET_BATTLE_OBJECT_CHALLENGER_SIDE   = 6,    // the ground a team stands on, affects every pet of the team
    PET_BATTLE_OBJECT_OPPONENT_SIDE     = 7,
    PET_BATTLE_OBJECT_WEATHER           = 8,    // affects every pet of the battle
    PET_BATTLE_OBJECT_MAX               = 9
};

enum PetBattleAbilityTarget : uint8
{
    PET_BATTLE_ABILITY_TARGET_NONE                 = 0,
    PET_BATTLE_ABILITY_TARGET_CASTER               = 1,
    PET_BATTLE_ABILITY_TARGET_ENEMY                = 2,
    PET_BATTLE_ABILITY_TARGET_OWN_TEAM             = 3,
    PET_BATTLE_ABILITY_TARGET_OWN_PET_1            = 4,
    PET_BATTLE_ABILITY_TARGET_OWN_PET_2            = 5,
    PET_BATTLE_ABILITY_TARGET_OWN_PET_3            = 6,
    PET_BATTLE_ABILITY_TARGET_ENEMY_TEAM           = 7,
    PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1          = 8,
    PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2          = 9,
    PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3          = 10,
    PET_BATTLE_ABILITY_TARGET_ALL_PETS             = 11,
    PET_BATTLE_ABILITY_TARGET_OWN_TEAM_WITH_DEAD   = 12,
    PET_BATTLE_ABILITY_TARGET_CASTER_AND_ENEMY     = 13,
    PET_BATTLE_ABILITY_TARGET_WEATHER              = 14,
    PET_BATTLE_ABILITY_TARGET_OWN_SIDE             = 15,
    PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE           = 16,
    PET_BATTLE_ABILITY_TARGET_OWN_FRONT_PET        = 17,
    PET_BATTLE_ABILITY_TARGET_ENEMY_FRONT_PET      = 18,
};

enum BattlePetAbilityFlags
{
    BATTLE_PET_ABILITY_FLAG_NEGATIVE                = 0x1,
    BATTLE_PET_ABILITY_FLAG_NO_PROCS                = 0x2,  // its effects don't trigger other abilities
    BATTLE_PET_ABILITY_FLAG_HIDDEN                  = 0x4   // the client isn't told about its auras
};

struct BattlePetAbilityTurnInfo
{
    BattlePetAbilityTurnEntry const* Entry;
    std::vector<BattlePetAbilityEffectEntry const*> Effects;    // sorted by the order they happen
};

// everything the client files know about an ability
struct BattlePetAbilityInfo
{
    BattlePetAbilityEntry const* Entry = nullptr;
    std::vector<BattlePetAbilityTurnInfo> Turns;
    std::vector<BattlePetAbilityStateEntry const*> States;
    uint32 MaxDuration = 0;
    bool IsControl = false;                                     // stuns, locks or webs the target, some pets are immune

    bool HasProc(int32 procType) const;
};

BattlePetAbilityInfo const* GetBattlePetAbilityInfo(uint32 abilityId);

enum PetBattleEffectFlags : uint32;

// shared by all effects of one cast
struct PetBattleCast
{
    BattlePetAbilityInfo const* Ability = nullptr;
    int8 Caster = PET_BATTLE_OBJECT_NONE;
    int8 AuraTarget = PET_BATTLE_OBJECT_NONE;                   // who carries the aura if the effects belong to one
    uint16 SourceAura = 0;
    bool Triggered = false;                                     // can't trigger other abilities

    // implicit targets of the effects that failed so far, later effects can depend on them
    std::vector<uint8> FailedTargets;
};

class BattlePetAbilityEffect
{
    friend struct BattlePetEffectTypes;

public:
    BattlePetAbilityEffect(PetBattle* petBattle, PetBattleCast& cast, BattlePetAbilityEffectEntry const* effectEntry)
        : m_petBattle(petBattle), m_cast(cast), m_effectEntry(effectEntry) { }

    // returns false if the remaining effects of the turn must not happen
    bool Execute();

    // used by handlers and by things that happen without an ability
    bool SetHealth(int8 target, int32 health, bool ignoreUnkillable = false);
    void Kill(int8 target, bool forced);
    void ApplyPassiveAuras(int8 target);

private:
    bool HandleAura();
    bool HandleAuraChanceByState();
    bool HandleAuraIfFirst();
    bool HandleAuraWithCasterState();
    bool HandleCatch();
    bool HandleCheckFailure();
    bool HandleCheckMiss();
    bool HandleCheckState();
    bool HandleClearState();
    bool HandleControlAura();
    bool HandleDamage();
    bool HandleDamageBonusState();
    bool HandleDamageCasterHealth();
    bool HandleDamageExceptState();
    bool HandleDamageExecute();
    bool HandleDamageIfFirst();
    bool HandleDamageIfSecond();
    bool HandleDamageLastHitTaken();
    bool HandleDamageLowerHealth();
    bool HandleDamageMaxHealth();
    bool HandleDamageNonLethal();
    bool HandleDamageSureHit();
    bool HandleDamageSwitchAura();
    bool HandleDamageWithState();
    bool HandleDamageWithTargetState();
    bool HandleEqualizeHealth();
    bool HandleExtraDamage();
    bool HandleHeal();
    bool HandleHealCasterWithState();
    bool HandleHealDamageDealt();
    bool HandleHealDamageTaken();
    bool HandleHealPercent();
    bool HandleHealPetType();
    bool HandleHealWithState();
    bool HandleHealWithTargetState();
    bool HandleInitialise();
    bool HandleKill();
    bool HandleLimitedAura();
    bool HandleLockAbility();
    bool HandleLoseHealth();
    bool HandleModifyCasterState();
    bool HandleModifyState();
    bool HandlePermanentAura();
    bool HandleRampingDamage();
    bool HandleRefreshAura();
    bool HandleRemoveAllAuras();
    bool HandleRemoveAura();
    bool HandleResurrect();
    bool HandleRevive();
    bool HandleSetHealthPercent();
    bool HandleSetState();
    bool HandleSingleAura();
    bool HandleSplitDamage();
    bool HandleSwapHighestHealth();
    bool HandleSwapLowestHealth();
    bool HandleSwapRandom();
    bool HandleToggleAuraDamage();
    bool HandleToggleAuraGrowingHeal();
    bool HandleToggleAuraHeal();
    bool HandleToggleSideAuraDamage();
    bool HandleUpdatePriority();
    bool HandleWall();
    bool HandleWeather();

    void SelectTargets(uint8 implicitTarget);
    void AddTarget(int8 target);
    int8 GetTeamMember(uint8 teamIndex, uint8 number) const;
    bool HasEarlierFailure() const;

    int32 Property(uint8 index) const { return m_effectEntry->Properties[index]; }
    bool HasFailed() const;
    BattlePet* Caster() const;
    BattlePet* Target() const;
    bool IsCasterFirst() const;
    bool HasRequiredStates(uint8 casterProperty, uint8 targetProperty) const;

    int32 CalculateDamage(int32 damage);
    int32 CalculateHeal(int32 heal, bool usePower = true) const;
    void RollHit(int32 accuracy);

    void BlockDamage(int8 target, bool onlyAllAttacks, uint32& blockingAura);
    bool Damage(int8 target, int32 damage, bool periodic = false);
    bool Heal(int8 target, int32 heal);
    bool SetState(int8 target, uint32 state, int32 value);
    bool AddAura(int8 target, uint32 ability, int32 duration, uint8 maxAllowed = 1);
    bool ToggleAura(int8 target);
    bool SwapFrontPet(BattlePet* newFrontPet);

    PetBattle* m_petBattle;
    PetBattleCast& m_cast;
    BattlePetAbilityEffectEntry const* m_effectEntry;

    uint8 m_implicitTarget = PET_BATTLE_ABILITY_TARGET_NONE;
    std::vector<int8> m_targets;
    int8 m_target = PET_BATTLE_OBJECT_NONE;                     // current target being executed on
    uint32 m_flags = 0;                                         // PetBattleEffectFlags, result for the current target
    bool m_reportFailAsImmune = false;
    bool m_hasHealed = false;
    bool m_stop = false;
};

#endif
