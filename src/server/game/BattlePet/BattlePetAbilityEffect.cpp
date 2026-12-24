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

#include "BattlePetAbilityEffect.h"
#include "BattlePet.h"
#include "DB2Enums.h"
#include "DB2Stores.h"
#include "DBCStores.h"
#include "PetBattle.h"
#include "Random.h"
#include <algorithm>

namespace
{
int32 AddPercent(int32 value, int32 percent)
{
    return value + int32(float(value) * float(percent) / 100.0f);
}

int32 GetPercent(int32 value, int32 percent)
{
    return int32(float(value) * float(percent) / 100.0f);
}

typedef std::unordered_map<uint32, BattlePetAbilityInfo> BattlePetAbilityInfoStore;

BattlePetAbilityInfoStore LoadAbilityInfo()
{
    BattlePetAbilityInfoStore store;
    for (uint32 i = 0; i < sBattlePetAbilityStore.GetNumRows(); ++i)
        if (auto abilityEntry = sBattlePetAbilityStore.LookupEntry(i))
            store[abilityEntry->Id].Entry = abilityEntry;

    //                         turn id                 ability id  index of the turn
    std::unordered_map<uint32, std::pair<uint32, size_t>> turns;
    for (uint32 i = 0; i < sBattlePetAbilityTurnStore.GetNumRows(); ++i)
    {
        auto turnEntry = sBattlePetAbilityTurnStore.LookupEntry(i);
        if (!turnEntry)
            continue;

        auto ability = store.find(turnEntry->AbilityId);
        if (ability == store.end())
            continue;

        turns[turnEntry->Id] = { turnEntry->AbilityId, ability->second.Turns.size() };
        ability->second.Turns.push_back({ turnEntry, { } });
        ability->second.MaxDuration = std::max(ability->second.MaxDuration, turnEntry->Duration);
    }

    for (uint32 i = 0; i < sBattlePetAbilityEffectStore.GetNumRows(); ++i)
    {
        auto effectEntry = sBattlePetAbilityEffectStore.LookupEntry(i);
        if (!effectEntry)
            continue;

        auto turn = turns.find(effectEntry->AbilityTurnId);
        if (turn != turns.end())
            store[turn->second.first].Turns[turn->second.second].Effects.push_back(effectEntry);
    }

    for (auto&& ability : store)
        for (auto&& turn : ability.second.Turns)
            std::stable_sort(turn.Effects.begin(), turn.Effects.end(), [](BattlePetAbilityEffectEntry const* left, BattlePetAbilityEffectEntry const* right)
            {
                return left->OrderIndex < right->OrderIndex;
            });

    for (uint32 i = 0; i < sBattlePetAbilityStateStore.GetNumRows(); ++i)
    {
        auto stateEntry = sBattlePetAbilityStateStore.LookupEntry(i);
        if (!stateEntry || stateEntry->StateId >= BATTLE_PET_MAX_STATES)
            continue;

        auto ability = store.find(stateEntry->AbilityId);
        if (ability == store.end())
            continue;

        ability->second.States.push_back(stateEntry);
        if (IsBattlePetControlState(stateEntry->StateId))
            ability->second.IsControl = true;
    }

    return store;
}
}

bool BattlePetAbilityInfo::HasProc(int32 procType) const
{
    return std::any_of(Turns.begin(), Turns.end(), [procType](BattlePetAbilityTurnInfo const& turn)
    {
        return !turn.Entry->Duration && turn.Entry->ProcType == procType;
    });
}

BattlePetAbilityInfo const* GetBattlePetAbilityInfo(uint32 abilityId)
{
    // the client files don't change while the server is running
    static BattlePetAbilityInfoStore const store = LoadAbilityInfo();

    auto ability = store.find(abilityId);
    return ability != store.end() ? &ability->second : nullptr;
}

// -------------------------------------------------------------------------------

struct BattlePetEffectType
{
    bool (BattlePetAbilityEffect::*Handle)();
    PetBattleAbilityTarget Target;

    // index of the property with this meaning, -1 if the effect has none
    int8 Accuracy;
    int8 IsPeriodic;
    int8 ChainFailure;                                          // only happens if no earlier effect failed
};

// effect types that aren't listed only play a visual
struct BattlePetEffectTypes
{
    static std::unordered_map<uint32, BattlePetEffectType> const Store;
};

std::unordered_map<uint32, BattlePetEffectType> const BattlePetEffectTypes::Store =
{
    {  23, { &BattlePetAbilityEffect::HandleHeal,                    PET_BATTLE_ABILITY_TARGET_CASTER,               1, -1, -1 } },
    {  24, { &BattlePetAbilityEffect::HandleDamage,                  PET_BATTLE_ABILITY_TARGET_ENEMY,                1,  2, -1 } },
    {  25, { &BattlePetAbilityEffect::HandleCatch,                   PET_BATTLE_ABILITY_TARGET_ENEMY,               -1, -1, -1 } },
    {  26, { &BattlePetAbilityEffect::HandleAura,                    PET_BATTLE_ABILITY_TARGET_CASTER,               1, -1, -1 } },
    {  27, { &BattlePetAbilityEffect::HandleRampingDamage,           PET_BATTLE_ABILITY_TARGET_ENEMY,                1, -1, -1 } },
    {  28, { &BattlePetAbilityEffect::HandlePermanentAura,           PET_BATTLE_ABILITY_TARGET_CASTER,               1, -1, -1 } },
    {  29, { &BattlePetAbilityEffect::HandleDamageWithState,         PET_BATTLE_ABILITY_TARGET_ENEMY,                1,  4, -1 } },
    {  31, { &BattlePetAbilityEffect::HandleSetState,                PET_BATTLE_ABILITY_TARGET_CASTER,              -1, -1, -1 } },
    {  32, { &BattlePetAbilityEffect::HandleHealDamageDealt,         PET_BATTLE_ABILITY_TARGET_CASTER,               1, -1,  2 } },
    {  44, { &BattlePetAbilityEffect::HandleHealDamageTaken,         PET_BATTLE_ABILITY_TARGET_CASTER,               1, -1, -1 } },
    {  49, { &BattlePetAbilityEffect::HandleRemoveAura,              PET_BATTLE_ABILITY_TARGET_CASTER,              -1, -1, -1 } },
    {  50, { &BattlePetAbilityEffect::HandleLimitedAura,             PET_BATTLE_ABILITY_TARGET_ENEMY,                1, -1,  0 } },
    {  52, { &BattlePetAbilityEffect::HandleSingleAura,              PET_BATTLE_ABILITY_TARGET_ENEMY,                1, -1,  0 } },
    {  53, { &BattlePetAbilityEffect::HandleHealPercent,             PET_BATTLE_ABILITY_TARGET_CASTER,               1, -1, -1 } },
    {  54, { &BattlePetAbilityEffect::HandleLimitedAura,             PET_BATTLE_ABILITY_TARGET_ENEMY,                1, -1,  0 } },
    {  59, { &BattlePetAbilityEffect::HandleDamageLowerHealth,       PET_BATTLE_ABILITY_TARGET_ENEMY,                1,  2, -1 } },
    {  61, { &BattlePetAbilityEffect::HandleHealWithTargetState,     PET_BATTLE_ABILITY_TARGET_OWN_TEAM_WITH_DEAD,   1, -1, -1 } },
    {  62, { &BattlePetAbilityEffect::HandleDamageMaxHealth,         PET_BATTLE_ABILITY_TARGET_ENEMY,                1,  2, -1 } },
    {  63, { &BattlePetAbilityEffect::HandleSingleAura,              PET_BATTLE_ABILITY_TARGET_CASTER,               1, -1, -1 } },
    {  65, { &BattlePetAbilityEffect::HandleDamageBonusState,        PET_BATTLE_ABILITY_TARGET_ENEMY,                1,  4, -1 } },
    {  66, { &BattlePetAbilityEffect::HandleDamageExecute,           PET_BATTLE_ABILITY_TARGET_ENEMY,                1, -1, -1 } },
    {  67, { &BattlePetAbilityEffect::HandleEqualizeHealth,          PET_BATTLE_ABILITY_TARGET_ENEMY,                0, -1, -1 } },
    {  68, { &BattlePetAbilityEffect::HandleDamageCasterHealth,      PET_BATTLE_ABILITY_TARGET_CASTER,               1,  2, -1 } },
    {  72, { &BattlePetAbilityEffect::HandleToggleAuraHeal,          PET_BATTLE_ABILITY_TARGET_CASTER,               1, -1, -1 } },
    {  74, { &BattlePetAbilityEffect::HandleInitialise,              PET_BATTLE_ABILITY_TARGET_CASTER,              -1, -1, -1 } },
    {  75, { &BattlePetAbilityEffect::HandleToggleSideAuraDamage,    PET_BATTLE_ABILITY_TARGET_ENEMY,                1, -1, -1 } },
    {  76, { &BattlePetAbilityEffect::HandleToggleAuraDamage,        PET_BATTLE_ABILITY_TARGET_ENEMY,                1, -1, -1 } },
    {  77, { &BattlePetAbilityEffect::HandleToggleAuraDamage,        PET_BATTLE_ABILITY_TARGET_ENEMY,                1, -1, -1 } },
    {  78, { &BattlePetAbilityEffect::HandleToggleAuraGrowingHeal,   PET_BATTLE_ABILITY_TARGET_CASTER,              -1, -1, -1 } },
    {  79, { &BattlePetAbilityEffect::HandleModifyState,             PET_BATTLE_ABILITY_TARGET_CASTER,              -1, -1, -1 } },
    {  80, { &BattlePetAbilityEffect::HandleWeather,                 PET_BATTLE_ABILITY_TARGET_WEATHER,              1, -1,  3 } },
    {  85, { &BattlePetAbilityEffect::HandleClearState,              PET_BATTLE_ABILITY_TARGET_ENEMY,               -1, -1, -1 } },
    {  86, { &BattlePetAbilityEffect::HandleDamageSwitchAura,        PET_BATTLE_ABILITY_TARGET_ENEMY,               -1, -1, -1 } },
    {  96, { &BattlePetAbilityEffect::HandleDamageSureHit,           PET_BATTLE_ABILITY_TARGET_ENEMY,               -1,  4, -1 } },
    { 100, { &BattlePetAbilityEffect::HandleHealPetType,             PET_BATTLE_ABILITY_TARGET_CASTER,               1, -1, -1 } },
    { 103, { &BattlePetAbilityEffect::HandleDamageIfFirst,           PET_BATTLE_ABILITY_TARGET_ENEMY,                1, -1, -1 } },
    { 104, { &BattlePetAbilityEffect::HandleHealCasterWithState,     PET_BATTLE_ABILITY_TARGET_ENEMY,                1, -1, -1 } },
    { 107, { &BattlePetAbilityEffect::HandleSwapRandom,              PET_BATTLE_ABILITY_TARGET_ENEMY,                0, -1, -1 } },
    { 111, { &BattlePetAbilityEffect::HandleResurrect,               PET_BATTLE_ABILITY_TARGET_CASTER,              -1, -1, -1 } },
    { 116, { &BattlePetAbilityEffect::HandleUpdatePriority,          PET_BATTLE_ABILITY_TARGET_CASTER,              -1, -1, -1 } },
    { 121, { &BattlePetAbilityEffect::HandleLoseHealth,              PET_BATTLE_ABILITY_TARGET_CASTER,              -1, -1, -1 } },
    { 128, { &BattlePetAbilityEffect::HandleSetHealthPercent,        PET_BATTLE_ABILITY_TARGET_ENEMY,               -1, -1, -1 } },
    { 129, { &BattlePetAbilityEffect::HandleLockAbility,             PET_BATTLE_ABILITY_TARGET_ENEMY,               -1, -1, -1 } },
    { 131, { &BattlePetAbilityEffect::HandleAuraIfFirst,             PET_BATTLE_ABILITY_TARGET_ENEMY,                1, -1,  0 } },
    { 135, { &BattlePetAbilityEffect::HandleKill,                    PET_BATTLE_ABILITY_TARGET_CASTER,               0, -1, -1 } },
    { 136, { &BattlePetAbilityEffect::HandleRemoveAllAuras,          PET_BATTLE_ABILITY_TARGET_CASTER,              -1, -1, -1 } },
    { 137, { &BattlePetAbilityEffect::HandleAuraWithCasterState,     PET_BATTLE_ABILITY_TARGET_CASTER,              -1, -1,  5 } },
    { 138, { &BattlePetAbilityEffect::HandleModifyCasterState,       PET_BATTLE_ABILITY_TARGET_ENEMY,               -1, -1, -1 } },
    { 139, { &BattlePetAbilityEffect::HandleSwapLowestHealth,        PET_BATTLE_ABILITY_TARGET_ENEMY,                0, -1, -1 } },
    { 140, { &BattlePetAbilityEffect::HandleRefreshAura,             PET_BATTLE_ABILITY_TARGET_ENEMY,               -1, -1, -1 } },
    { 141, { &BattlePetAbilityEffect::HandleSplitDamage,             PET_BATTLE_ABILITY_TARGET_ENEMY_TEAM,           1, -1, -1 } },
    { 145, { &BattlePetAbilityEffect::HandleSwapHighestHealth,       PET_BATTLE_ABILITY_TARGET_ENEMY,                0, -1, -1 } },
    { 149, { &BattlePetAbilityEffect::HandleDamageNonLethal,         PET_BATTLE_ABILITY_TARGET_ENEMY,                1,  2, -1 } },
    { 150, { &BattlePetAbilityEffect::HandleWall,                    PET_BATTLE_ABILITY_TARGET_OWN_SIDE,             1, -1,  0 } },
    { 156, { &BattlePetAbilityEffect::HandleCheckState,              PET_BATTLE_ABILITY_TARGET_ENEMY,               -1, -1, -1 } },
    { 157, { &BattlePetAbilityEffect::HandleCheckState,              PET_BATTLE_ABILITY_TARGET_CASTER,              -1, -1, -1 } },
    { 158, { &BattlePetAbilityEffect::HandleCheckFailure,            PET_BATTLE_ABILITY_TARGET_CASTER,              -1, -1, -1 } },
    { 160, { &BattlePetAbilityEffect::HandleDamageIfSecond,          PET_BATTLE_ABILITY_TARGET_ENEMY,                1, -1, -1 } },
    { 164, { &BattlePetAbilityEffect::HandleExtraDamage,             PET_BATTLE_ABILITY_TARGET_ENEMY,                1,  2, -1 } },
    { 165, { &BattlePetAbilityEffect::HandleRevive,                  PET_BATTLE_ABILITY_TARGET_CASTER,               0, -1, -1 } },
    { 168, { &BattlePetAbilityEffect::HandleLimitedAura,             PET_BATTLE_ABILITY_TARGET_ENEMY,                1, -1,  0 } },
    { 169, { &BattlePetAbilityEffect::HandleDamageExceptState,       PET_BATTLE_ABILITY_TARGET_ENEMY,                1,  4, -1 } },
    { 170, { &BattlePetAbilityEffect::HandleDamageWithTargetState,   PET_BATTLE_ABILITY_TARGET_ENEMY,                1,  4, -1 } },
    { 171, { &BattlePetAbilityEffect::HandleHealWithState,           PET_BATTLE_ABILITY_TARGET_CASTER,               1, -1, -1 } },
    { 172, { &BattlePetAbilityEffect::HandleAuraChanceByState,       PET_BATTLE_ABILITY_TARGET_ENEMY,               -1, -1,  4 } },
    { 177, { &BattlePetAbilityEffect::HandleCheckState,              PET_BATTLE_ABILITY_TARGET_ENEMY,               -1, -1, -1 } },
    { 178, { &BattlePetAbilityEffect::HandleControlAura,             PET_BATTLE_ABILITY_TARGET_ENEMY,                1, -1,  4 } },
    { 179, { &BattlePetAbilityEffect::HandleDamage,                  PET_BATTLE_ABILITY_TARGET_ENEMY,                1,  2, -1 } },
    { 194, { &BattlePetAbilityEffect::HandleCheckMiss,               PET_BATTLE_ABILITY_TARGET_CASTER,              -1, -1, -1 } },
    { 197, { &BattlePetAbilityEffect::HandleDamageLastHitTaken,      PET_BATTLE_ABILITY_TARGET_ENEMY,                1, -1, -1 } },
    { 204, { &BattlePetAbilityEffect::HandleDamageLastHitTaken,      PET_BATTLE_ABILITY_TARGET_ENEMY,                1,  2, -1 } },
};

// Effects that have another target than the others of their type. The client files don't contain it, only the description of the ability tells it.
static std::unordered_map<uint32, PetBattleAbilityTarget> const EffectTargets =
{
    {  358, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Volcano (176)
    {  375, PET_BATTLE_ABILITY_TARGET_OWN_PET_1           },  // Accuracy (188)
    {  376, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Cyclone (189)
    {  377, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Cyclone (190)
    {  407, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Death and Decay (214)
    {  429, PET_BATTLE_ABILITY_TARGET_OWN_PET_1           },  // Cleansing Rain (230)
    {  431, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Swarm of Flies (232)
    {  456, PET_BATTLE_ABILITY_TARGET_OWN_PET_1           },  // Uncanny Luck (252)
    {  458, PET_BATTLE_ABILITY_TARGET_OWN_FRONT_PET       },  // Tranquility (255)
    {  459, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // Tranquility (254)
    {  461, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Starfall (258)
    {  485, PET_BATTLE_ABILITY_TARGET_OWN_FRONT_PET       },  // Wish (274)
    {  486, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // Wish (273)
    {  499, PET_BATTLE_ABILITY_TARGET_ENEMY               },  // Explode (282)
    {  511, PET_BATTLE_ABILITY_TARGET_OWN_PET_1           },  // Inspiring Song (298)
    {  512, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // Inspiring Song (298)
    {  513, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // Inspiring Song (298)
    {  514, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Arcane Explosion (299)
    {  515, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Arcane Explosion (299)
    {  516, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Arcane Explosion (299)
    {  537, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Magma Wave (319)
    {  538, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Magma Wave (319)
    {  539, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Magma Wave (319)
    {  540, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // Magma Wave (319)
    {  541, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Magma Wave (319)
    {  542, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Unholy Ascension (321)
    {  544, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Unholy Ascension (321)
    {  564, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // Decoy (334)
    {  603, PET_BATTLE_ABILITY_TARGET_OWN_PET_1           },  // Dazzling Dance (366)
    {  625, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Brittle Webbing (381)
    {  634, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // XE-321 Boombot (386)
    {  636, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Tympanic Tantrum (387)
    {  637, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Tympanic Tantrum (387)
    {  639, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Tympanic Tantrum (387)
    {  640, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Tympanic Tantrum (387)
    {  642, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Tympanic Tantrum (387)
    {  643, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Tympanic Tantrum (387)
    {  650, PET_BATTLE_ABILITY_TARGET_OWN_FRONT_PET       },  // Soothing Mists (395)
    {  651, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // Soothing Mists (396)
    {  657, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Entangling Roots (400)
    {  662, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Stun Seed (402)
    {  663, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Sunlight (404)
    {  669, PET_BATTLE_ABILITY_TARGET_ENEMY_FRONT_PET     },  // Immolation (408)
    {  684, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Geyser (418)
    {  685, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Tidal Wave (419)
    {  686, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Tidal Wave (419)
    {  687, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Tidal Wave (419)
    {  688, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // Tidal Wave (419)
    {  689, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Tidal Wave (419)
    {  737, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // Clean-Up (456)
    {  738, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Clean-Up (456)
    {  791, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Flamethrower (503)
    {  799, PET_BATTLE_ABILITY_TARGET_OWN_FRONT_PET       },  // Renewing Mists (510)
    {  800, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // Renewing Mists (511)
    {  801, PET_BATTLE_ABILITY_TARGET_ENEMY_FRONT_PET     },  // Whirlpool (512)
    {  802, PET_BATTLE_ABILITY_TARGET_ENEMY_FRONT_PET     },  // Whirlpool (512)
    {  803, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Whirlpool (513)
    {  812, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Stench (527)
    {  822, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // Rebuild (533)
    {  823, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // Rebuild (533)
    {  841, PET_BATTLE_ABILITY_TARGET_OWN_PET_1           },  // Bleat (539)
    {  842, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // Bleat (539)
    {  843, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // Bleat (539)
    {  910, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Banana Barrage (352)
    {  962, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // Perk Up (576)
    {  984, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Arcane Storm (589)
    { 1008, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Elementium Bolt (606)
    { 1012, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // Ancient Blessing (611)
    { 1066, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Ice Tomb (624)
    { 1077, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Minefield (634)
    { 1089, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Quake (644)
    { 1090, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Quake (644)
    { 1091, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Quake (644)
    { 1092, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Quake (644)
    { 1093, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Quake (644)
    { 1094, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Quake (644)
    { 1095, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Quake (644)
    { 1096, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Quake (644)
    { 1097, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Quake (644)
    { 1106, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // BONESTORM (649)
    { 1107, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // BONESTORM (649)
    { 1112, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Ghostly Bite (654)
    { 1115, PET_BATTLE_ABILITY_TARGET_ENEMY               },  // Plagued Blood (658)
    { 1128, PET_BATTLE_ABILITY_TARGET_ENEMY               },  // Corpse Explosion (663)
    { 1177, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // Apocalypse (519)
    { 1295, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Egg Barrage (642)
    { 1297, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Nut Barrage (167)
    { 1308, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // Build Turret (710)
    { 1330, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Minefield (635)
    { 1331, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // Minefield (635)
    { 1338, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Rock Barrage (628)
    { 1347, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Mudslide (718)
    { 1354, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // Cleansing Rain (230)
    { 1355, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // Cleansing Rain (230)
    { 1357, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Sunlight (404)
    { 1358, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Sunlight (404)
    { 1376, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Starfall (258)
    { 1377, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Starfall (258)
    { 1378, PET_BATTLE_ABILITY_TARGET_OWN_PET_1           },  // Starfall (258)
    { 1379, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // Starfall (258)
    { 1380, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // Starfall (258)
    { 1384, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Slippery Ice (575)
    { 1423, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Toxic Smoke (640)
    { 1429, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Wild Winds (514)
    { 1431, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Cyclone (189)
    { 1432, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Cyclone (189)
    { 1443, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Nevermore (738)
    { 1446, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Dreadful Breath (668)
    { 1447, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Dreadful Breath (668)
    { 1448, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Dreadful Breath (668)
    { 1450, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Dreadful Breath (668)
    { 1451, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Dreadful Breath (668)
    { 1452, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Dreadful Breath (668)
    { 1454, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Dreadful Breath (668)
    { 1455, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Dreadful Breath (668)
    { 1456, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Dreadful Breath (668)
    { 1465, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Whirlwind (741)
    { 1466, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Whirlwind (741)
    { 1467, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Whirlwind (741)
    { 1476, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Leech Seed (744)
    { 1480, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Spore Shrooms (746)
    { 1495, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // Lucky Dance (757)
    { 1513, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Omnislash (768)
    { 1514, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Omnislash (768)
    { 1515, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Omnislash (768)
    { 1516, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Omnislash (768)
    { 1517, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Omnislash (768)
    { 1518, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Omnislash (768)
    { 1530, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Rapid Fire (774)
    { 1531, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Rapid Fire (774)
    { 1532, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Rapid Fire (774)
    { 1533, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Rapid Fire (774)
    { 1534, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Rapid Fire (774)
    { 1535, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Rapid Fire (774)
    { 1548, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Thunderbolt (779)
    { 1563, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Arcane Storm (589)
    { 1564, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Arcane Storm (589)
    { 1570, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Blistering Cold (786)
    { 1575, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // BONESTORM (649)
    { 1576, PET_BATTLE_ABILITY_TARGET_CASTER              },  // BONESTORM (649)
    { 1587, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Dark Rebirth (796)
    { 1614, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Bombing Run (647)
    { 1618, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Feign Death (568)
    { 1652, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Howling Blast (120)
    { 1653, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Howling Blast (120)
    { 1660, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Confusing Sting (633)
    { 1670, PET_BATTLE_ABILITY_TARGET_OWN_FRONT_PET       },  // Apocalypse (683)
    { 1671, PET_BATTLE_ABILITY_TARGET_ENEMY_FRONT_PET     },  // Apocalypse (682)
    { 1704, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Crystal Overload (262)
    { 1721, PET_BATTLE_ABILITY_TARGET_ENEMY               },  // Baneling Burst (836)
    { 1731, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // Dazzling Dance (366)
    { 1732, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // Dazzling Dance (366)
    { 1757, PET_BATTLE_ABILITY_TARGET_OWN_FRONT_PET       },  // Scorched Earth (171)
    { 1758, PET_BATTLE_ABILITY_TARGET_ENEMY_FRONT_PET     },  // Scorched Earth (171)
    { 1790, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Flamethrower (860)
    { 1911, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Stone Rush (621)
    { 1979, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Thunderbolt (779)
    { 1980, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Thunderbolt (779)
    { 2017, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Primal Cry (920)
    { 2018, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Primal Cry (920)
    { 2019, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Primal Cry (920)
    { 2020, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Primal Cry (920)
    { 2021, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Primal Cry (920)
    { 2022, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Primal Cry (920)
    { 2033, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // Healing Stream (922)
    { 2034, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // Healing Stream (922)
    { 2035, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Flux (923)
    { 2036, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Flux (923)
    { 2037, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Flux (923)
    { 2044, PET_BATTLE_ABILITY_TARGET_ENEMY               },  // Asleep (498)
    { 2046, PET_BATTLE_ABILITY_TARGET_ENEMY               },  // Asleep (926)
    { 2047, PET_BATTLE_ABILITY_TARGET_ENEMY               },  // Crystal Prison (734)
    { 2049, PET_BATTLE_ABILITY_TARGET_ENEMY               },  // Stunned (927)
    { 2053, PET_BATTLE_ABILITY_TARGET_ENEMY               },  // Polymorphed (822)
    { 2062, PET_BATTLE_ABILITY_TARGET_ENEMY               },  // Touch of the Animus (939)
    { 2065, PET_BATTLE_ABILITY_TARGET_OWN_PET_1           },  // High Fiber (941)
    { 2066, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // High Fiber (941)
    { 2067, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // High Fiber (941)
    { 2068, PET_BATTLE_ABILITY_TARGET_OWN_PET_1           },  // High Fiber (941)
    { 2069, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // High Fiber (941)
    { 2070, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // High Fiber (941)
    { 2072, PET_BATTLE_ABILITY_TARGET_OWN_PET_1           },  // High Fiber (941)
    { 2073, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // High Fiber (941)
    { 2074, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // High Fiber (941)
    { 2097, PET_BATTLE_ABILITY_TARGET_OWN_PET_1           },  // Body Slam (532)
    { 2107, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // Uncanny Luck (252)
    { 2108, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // Uncanny Luck (252)
    { 2110, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Stench (527)
    { 2138, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Howling Blast (120)
    { 2165, PET_BATTLE_ABILITY_TARGET_OWN_PET_1           },  // Autumn Breeze (964)
    { 2166, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // Autumn Breeze (964)
    { 2167, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // Autumn Breeze (964)
    { 2168, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Autumn Breeze (964)
    { 2169, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Autumn Breeze (964)
    { 2170, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Autumn Breeze (964)
    { 2191, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // Accuracy (188)
    { 2192, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // Accuracy (188)
    { 2197, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Moon Tears (979)
    { 2198, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Moon Tears (979)
    { 2199, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Moon Tears (979)
    { 2200, PET_BATTLE_ABILITY_TARGET_OWN_PET_1           },  // Moon Tears (979)
    { 2201, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // Moon Tears (979)
    { 2202, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // Moon Tears (979)
    { 2204, PET_BATTLE_ABILITY_TARGET_OWN_PET_1           },  // Moon Dance (980)
    { 2205, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // Moon Dance (980)
    { 2206, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // Moon Dance (980)
    { 2213, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Apocalypse (519)
    { 2215, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Stench (527)
    { 2216, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Unholy Ascension (321)
    { 2226, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Make it Rain (985)
    { 2238, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Haymaker (762)
    { 2278, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Gold Rush (1003)
    { 2287, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Inebriate (1010)
    { 2289, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Inebriate (1010)
    { 2291, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Inebriate (1010)
    { 2295, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Call of Winter (1013)
    { 2296, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Call of Winter (1013)
    { 2297, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Call of Winter (1013)
    { 2298, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Call of Winter (1013)
    { 2299, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Call of Winter (1013)
    { 2300, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Call of Winter (1013)
    { 2327, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Armageddon (1025)
    { 2328, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Armageddon (1025)
    { 2329, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Armageddon (1025)
    { 2330, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Armageddon (1025)
    { 2339, PET_BATTLE_ABILITY_TARGET_ENEMY               },  // Stunned (1030)
    { 2341, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Jadefire Lightning (1031)
    { 2342, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Jadefire Lightning (1031)
    { 2343, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Jadefire Lightning (1031)
    { 2344, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // Celestial Blessing (1032)
    { 2348, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Spiritfire Beam (1035)
    { 2349, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Spiritfire Beam (1035)
    { 2350, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Spiritfire Beam (1035)
    { 2360, PET_BATTLE_ABILITY_TARGET_OWN_PET_1           },  // Nimbus (1040)
    { 2361, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // Nimbus (1040)
    { 2362, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // Nimbus (1040)
    { 2375, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1         },  // Acid Rain (1051)
    { 2376, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Acid Rain (1051)
    { 2377, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Acid Rain (1051)
    { 2400, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2         },  // Pheromones (1064)
    { 2401, PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3         },  // Pheromones (1064)
    { 2421, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Booby-Trapped Presents (1080)
    { 2422, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Booby-Trapped Presents (1081)
    { 2423, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // Booby-Trapped Presents (1081)
    { 2424, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Booby-Trapped Presents (1080)
    { 2425, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Minefield (634)
    { 2429, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Fade (1084)
    { 2436, PET_BATTLE_ABILITY_TARGET_OWN_SIDE            },  // Sanctified Ground (1033)
    { 2451, PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE          },  // Bone Barrage (1091)
    { 2494, PET_BATTLE_ABILITY_TARGET_OWN_PET_1           },  // Shieldstorm (1101)
    { 2495, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // Shieldstorm (1101)
    { 2496, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // Shieldstorm (1101)
    { 2514, PET_BATTLE_ABILITY_TARGET_OWN_PET_1           },  // The Good Stuff (1109)
    { 2515, PET_BATTLE_ABILITY_TARGET_OWN_PET_2           },  // The Good Stuff (1109)
    { 2538, PET_BATTLE_ABILITY_TARGET_OWN_PET_3           },  // The Good Stuff (1109)
    { 2540, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Righteous Inspiration (1103)
    { 2541, PET_BATTLE_ABILITY_TARGET_OWN_FRONT_PET       },  // Righteous Inspiration (1103)
    { 2556, PET_BATTLE_ABILITY_TARGET_CASTER              },  // Portal (1125)
};

bool BattlePetAbilityEffect::HasFailed() const
{
    return (m_flags & PET_BATTLE_EFFECT_FAIL_MASK) != 0;
}

BattlePet* BattlePetAbilityEffect::Caster() const
{
    return m_petBattle->GetPet(m_cast.Caster);
}

BattlePet* BattlePetAbilityEffect::Target() const
{
    return m_petBattle->GetPet(m_target);
}

bool BattlePetAbilityEffect::IsCasterFirst() const
{
    return m_petBattle->GetFirstTeam() == PetBattle::GetTeamOfObject(m_cast.Caster);
}

static bool IsTeamMemberTarget(uint8 implicitTarget)
{
    return (implicitTarget >= PET_BATTLE_ABILITY_TARGET_OWN_PET_1 && implicitTarget <= PET_BATTLE_ABILITY_TARGET_OWN_PET_3)
        || (implicitTarget >= PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1 && implicitTarget <= PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3);
}

// An ability that hits a whole team has effects for each of its pets. A miss on one pet doesn't matter for the others.
bool BattlePetAbilityEffect::HasEarlierFailure() const
{
    if (!IsTeamMemberTarget(m_implicitTarget))
        return !m_cast.FailedTargets.empty();

    return std::find(m_cast.FailedTargets.begin(), m_cast.FailedTargets.end(), m_implicitTarget) != m_cast.FailedTargets.end();
}

bool BattlePetAbilityEffect::Execute()
{
    auto effectType = BattlePetEffectTypes::Store.find(m_effectEntry->EffectProperty);
    if (effectType == BattlePetEffectTypes::Store.end())
        return true;

    BattlePetEffectType const& info = effectType->second;

    auto effectTarget = EffectTargets.find(m_effectEntry->Id);
    m_implicitTarget = effectTarget != EffectTargets.end() ? effectTarget->second : info.Target;

    SelectTargets(m_implicitTarget);

    if (m_targets.empty())
    {
        // a team can have fewer than three living pets
        if (!IsTeamMemberTarget(m_implicitTarget))
            m_cast.FailedTargets.push_back(m_implicitTarget);
        return true;
    }

    bool success = true;
    for (int8 target : m_targets)
    {
        m_target = target;
        m_flags = PET_BATTLE_EFFECT_FLAG_NONE;

        bool isEnemy = Target() && PetBattle::GetTeamOfObject(m_target) != PetBattle::GetTeamOfObject(m_cast.Caster);
        if (isEnemy && m_petBattle->GetOwnState(m_target, BATTLE_PET_STATE_UNTARGETABLE))
            m_flags |= PET_BATTLE_EFFECT_FLAG_DODGE;

        if (info.Accuracy >= 0 && Property(info.Accuracy) > 0)
            RollHit(Property(info.Accuracy));

        if (info.ChainFailure >= 0 && Property(info.ChainFailure) && info.Handle != &BattlePetAbilityEffect::HandleControlAura && HasEarlierFailure())
        {
            success = false;
            continue;
        }

        success &= (this->*info.Handle)();
    }

    if (!success)
        m_cast.FailedTargets.push_back(m_implicitTarget);

    return !m_stop;
}

// The first member is the front pet, the others follow in the order of their slots.
int8 BattlePetAbilityEffect::GetTeamMember(uint8 teamIndex, uint8 number) const
{
    auto team = m_petBattle->GetTeam(PetBattleTeamIndex(teamIndex));
    if (!number)
        return team->GetActivePet()->GetGlobalIndex();

    for (auto&& battlePet : team->BattlePets)
        if (battlePet != team->GetActivePet() && !--number)
            return battlePet->GetGlobalIndex();

    return PET_BATTLE_OBJECT_NONE;
}

void BattlePetAbilityEffect::SelectTargets(uint8 implicitTarget)
{
    uint8 ownTeam = PetBattle::GetTeamOfObject(m_cast.Caster);
    uint8 enemyTeam = ownTeam == PET_BATTLE_TEAM_CHALLANGER ? PET_BATTLE_TEAM_OPPONENT : PET_BATTLE_TEAM_CHALLANGER;

    // effects of an aura stay with the pet that carries it, even if the pet leaves the front
    if (m_petBattle->GetPet(m_cast.AuraTarget))
    {
        bool isEnemy = PetBattle::GetTeamOfObject(m_cast.AuraTarget) == enemyTeam;
        if ((implicitTarget == PET_BATTLE_ABILITY_TARGET_CASTER && !isEnemy) || (implicitTarget == PET_BATTLE_ABILITY_TARGET_ENEMY && isEnemy))
            return AddTarget(m_cast.AuraTarget);
    }

    switch (implicitTarget)
    {
        case PET_BATTLE_ABILITY_TARGET_CASTER:
            AddTarget(m_cast.Caster);
            break;
        case PET_BATTLE_ABILITY_TARGET_ENEMY:
        case PET_BATTLE_ABILITY_TARGET_ENEMY_FRONT_PET:
            AddTarget(GetTeamMember(enemyTeam, 0));
            break;
        case PET_BATTLE_ABILITY_TARGET_OWN_FRONT_PET:
            AddTarget(GetTeamMember(ownTeam, 0));
            break;
        case PET_BATTLE_ABILITY_TARGET_OWN_PET_1:
        case PET_BATTLE_ABILITY_TARGET_OWN_PET_2:
        case PET_BATTLE_ABILITY_TARGET_OWN_PET_3:
            AddTarget(GetTeamMember(ownTeam, implicitTarget - PET_BATTLE_ABILITY_TARGET_OWN_PET_1));
            break;
        case PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1:
        case PET_BATTLE_ABILITY_TARGET_ENEMY_PET_2:
        case PET_BATTLE_ABILITY_TARGET_ENEMY_PET_3:
            AddTarget(GetTeamMember(enemyTeam, implicitTarget - PET_BATTLE_ABILITY_TARGET_ENEMY_PET_1));
            break;
        case PET_BATTLE_ABILITY_TARGET_OWN_TEAM:
        case PET_BATTLE_ABILITY_TARGET_OWN_TEAM_WITH_DEAD:
            for (auto&& battlePet : m_petBattle->GetTeam(PetBattleTeamIndex(ownTeam))->BattlePets)
            {
                if (implicitTarget == PET_BATTLE_ABILITY_TARGET_OWN_TEAM)
                    AddTarget(battlePet->GetGlobalIndex());
                else
                    m_targets.push_back(battlePet->GetGlobalIndex());
            }
            break;
        case PET_BATTLE_ABILITY_TARGET_ENEMY_TEAM:
            for (auto&& battlePet : m_petBattle->GetTeam(PetBattleTeamIndex(enemyTeam))->BattlePets)
                AddTarget(battlePet->GetGlobalIndex());
            break;
        case PET_BATTLE_ABILITY_TARGET_ALL_PETS:
            for (int8 i = PET_BATTLE_OBJECT_FIRST_PET; i < PET_BATTLE_OBJECT_MAX_PETS; ++i)
                AddTarget(i);
            break;
        case PET_BATTLE_ABILITY_TARGET_CASTER_AND_ENEMY:
            AddTarget(m_cast.Caster);
            AddTarget(GetTeamMember(enemyTeam, 0));
            break;
        case PET_BATTLE_ABILITY_TARGET_WEATHER:
            AddTarget(PET_BATTLE_OBJECT_WEATHER);
            break;
        case PET_BATTLE_ABILITY_TARGET_OWN_SIDE:
            AddTarget(PET_BATTLE_OBJECT_CHALLENGER_SIDE + ownTeam);
            break;
        case PET_BATTLE_ABILITY_TARGET_ENEMY_SIDE:
            AddTarget(PET_BATTLE_OBJECT_CHALLENGER_SIDE + enemyTeam);
            break;
        default:
            break;
    }
}

void BattlePetAbilityEffect::AddTarget(int8 target)
{
    if (target < PET_BATTLE_OBJECT_MAX_PETS)
    {
        auto battlePet = m_petBattle->GetPet(target);
        if (!battlePet)
            return;

        if (!battlePet->IsAlive())
        {
            switch (m_effectEntry->EffectProperty)
            {
                // these also work on dead pets
                case 104:
                case 111:
                case 139:
                case 145:
                case 157:
                case 165:
                    break;
                default:
                    return;
            }
        }
    }

    m_targets.push_back(target);
}

bool BattlePetAbilityEffect::HasRequiredStates(uint8 casterProperty, uint8 targetProperty) const
{
    if (uint32 state = Property(casterProperty))
        if (!m_petBattle->GetState(m_cast.Caster, state))
            return false;

    if (uint32 state = Property(targetProperty))
        if (!m_petBattle->GetState(m_target, state))
            return false;

    return true;
}

// -------------------------------------------------------------------------------

void BattlePetAbilityEffect::RollHit(int32 accuracy)
{
    bool isSelf = m_cast.Caster == m_target;

    accuracy += m_petBattle->GetState(m_cast.Caster, BATTLE_PET_STATE_STAT_ACCURACY);
    if (!isSelf)
        accuracy -= m_petBattle->GetState(m_target, BATTLE_PET_STATE_STAT_DODGE);

    // every level the target is higher makes it harder to hit
    if (Caster() && Target() && Target()->GetLevel() > Caster()->GetLevel())
        accuracy -= 2 * (Target()->GetLevel() - Caster()->GetLevel());

    if (accuracy < 100 && accuracy <= irand(0, 99))
        m_flags |= PET_BATTLE_EFFECT_FLAG_MISS;

    if (!isSelf && m_petBattle->GetState(m_target, BATTLE_PET_STATE_UNTARGETABLE))
        m_flags |= PET_BATTLE_EFFECT_FLAG_MISS;
}

int32 BattlePetAbilityEffect::CalculateDamage(int32 damage)
{
    auto caster = Caster();
    auto target = Target();
    if (!caster || !target)
        return 0;

    int32 powerPercent = caster->GetPower() * 5;
    damage = AddPercent(damage + m_petBattle->GetState(m_cast.Caster, BATTLE_PET_STATE_ADD_FLAT_DAMAGE_DEALT), powerPercent);

    // strong and weak pet families
    uint32 abilityFamily = m_cast.Ability->Entry->FamilyId;
    if (abilityFamily < BATTLE_PET_FAMILY_COUNT)
    {
        if (auto damageModEntry = sGtBattlePetTypeDamageModStore.LookupEntry(target->GetFamilty() * BATTLE_PET_FAMILY_COUNT + abilityFamily))
        {
            int32 familyPercent = int32(damageModEntry->Modifier * 100.0f) - 100;
            if (familyPercent > 0)
                m_flags |= PET_BATTLE_EFFECT_FLAG_STRONG;
            else if (familyPercent < 0)
                m_flags |= PET_BATTLE_EFFECT_FLAG_WEAK;

            damage = AddPercent(damage, familyPercent);
        }
    }

    damage = AddPercent(damage, m_petBattle->GetState(m_cast.Caster, BATTLE_PET_STATE_MOD_DAMAGE_DEALT_PCT)
        + m_petBattle->GetState(m_target, BATTLE_PET_STATE_MOD_DAMAGE_TAKEN_PCT));

    // weather and other effects that change the damage of a single family
    int32 familyBonus = 0;
    if (m_petBattle->GetState(m_cast.Caster, BATTLE_PET_STATE_MOD_PET_TYPE_ID) == int32(abilityFamily + 1))
        familyBonus += m_petBattle->GetState(m_cast.Caster, BATTLE_PET_STATE_MOD_PET_TYPE_DAMAGE_DEALT_PCT);
    if (m_petBattle->GetState(m_target, BATTLE_PET_STATE_MOD_PET_TYPE_ID) == int32(abilityFamily + 1))
        familyBonus += m_petBattle->GetState(m_target, BATTLE_PET_STATE_MOD_PET_TYPE_DAMAGE_TAKEN_PCT);
    damage = AddPercent(damage, familyBonus);

    if (m_petBattle->GetState(m_cast.Caster, BATTLE_PET_STATE_STAT_CRITICAL_CHANCE) > irand(0, 99))
    {
        m_flags |= PET_BATTLE_EFFECT_FLAG_CRITICAL;
        damage *= 2;
    }

    damage += AddPercent(m_petBattle->GetState(m_target, BATTLE_PET_STATE_ADD_FLAT_DAMAGE_TAKEN), powerPercent);
    return damage;
}

int32 BattlePetAbilityEffect::CalculateHeal(int32 heal, bool usePower) const
{
    if (usePower && Caster())
        heal = AddPercent(heal, Caster()->GetPower() * 5);

    return AddPercent(heal, m_petBattle->GetState(m_cast.Caster, BATTLE_PET_STATE_MOD_HEALING_DEALT_PCT)
        + m_petBattle->GetState(m_target, BATTLE_PET_STATE_MOD_HEALING_TAKEN_PCT));
}

// walls, shields and decoys block a number of attacks
void BattlePetAbilityEffect::BlockDamage(int8 target, bool onlyAllAttacks, uint32& blockingAura)
{
    if (m_flags & PET_BATTLE_EFFECT_FLAG_BLOCKED || m_petBattle->GetOwnState(target, BATTLE_PET_STATE_BLOCKED_ATTACKS) <= 0)
        return;

    // only some walls also block the attacks of the team they belong to
    if (onlyAllAttacks && !m_petBattle->GetOwnState(target, BATTLE_PET_STATE_BLOCKS_OWN_ATTACKS))
        return;

    auto aura = m_petBattle->GetAura(target, m_petBattle->GetOwnState(target, BATTLE_PET_STATE_BLOCKING_ABILITY));
    if (!aura)
        aura = m_petBattle->GetBlockingAura(target);
    if (!aura)
        return;

    aura->UseCharge();
    blockingAura = aura->GetId();
    m_flags |= PET_BATTLE_EFFECT_FLAG_BLOCKED;
}

bool BattlePetAbilityEffect::Damage(int8 target, int32 damage, bool periodic)
{
    auto battlePet = m_petBattle->GetPet(target);
    if (!battlePet)
        return false;

    if (!HasFailed() && damage <= 0)
        m_flags |= PET_BATTLE_EFFECT_FLAG_BLOCKED;

    uint32 blockingAura = 0;
    if (!HasFailed() && !periodic)
    {
        if (target != m_cast.Caster)
            BlockDamage(PET_BATTLE_OBJECT_CHALLENGER_SIDE + PetBattle::GetTeamOfObject(m_cast.Caster), true, blockingAura);
        BlockDamage(PET_BATTLE_OBJECT_CHALLENGER_SIDE + PetBattle::GetTeamOfObject(target), false, blockingAura);
        BlockDamage(target, false, blockingAura);
    }

    if (HasFailed())
    {
        damage = 0;
        if (m_reportFailAsImmune)
            m_flags = (m_flags & ~PET_BATTLE_EFFECT_FAIL_MASK) | PET_BATTLE_EFFECT_FLAG_IMMUNE;
    }
    else
    {
        auto effectType = BattlePetEffectTypes::Store.find(m_effectEntry->EffectProperty);
        bool isPeriodicEffect = effectType != BattlePetEffectTypes::Store.end() && effectType->second.IsPeriodic >= 0 && Property(effectType->second.IsPeriodic);

        // Aquatic (246): damage over time is halved
        if (isPeriodicEffect && m_petBattle->GetState(target, BATTLE_PET_STATE_PASSIVE_AQUATIC))
            damage /= 2;
        // Magic (243): a single attack can't take more than 35% of the maximum health
        else if (m_petBattle->GetState(target, BATTLE_PET_STATE_PASSIVE_MAGIC))
            damage = std::min(damage, GetPercent(battlePet->GetMaxHealth(), 35));
    }

    SetHealth(target, int32(battlePet->GetCurrentHealth()) - damage);

    if (blockingAura)
        if (auto aura = m_petBattle->GetAuraById(blockingAura))
            if (aura->GetCharges() <= 0)
                m_petBattle->RemoveAura(aura, m_effectEntry->Id, m_cast.Caster);

    if (damage > 0)
    {
        // used by abilities that depend on earlier hits, the client doesn't need to know them
        m_petBattle->SetOwnState(m_cast.Caster, BATTLE_PET_STATE_CONDITION_DID_DAMAGE_THIS_ROUND, m_effectEntry->Id);
        m_petBattle->SetOwnState(target, BATTLE_PET_STATE_CONDITION_WAS_DAMAGED_THIS_ROUND, 1);
        m_petBattle->SetOwnState(target, BATTLE_PET_STATE_LAST_HIT_TAKEN, damage);
        m_petBattle->SetOwnState(m_cast.Caster, BATTLE_PET_STATE_LAST_HIT_DEALT, damage);
    }

    if (!m_cast.Triggered && !HasFailed())
        m_petBattle->CastDamageProcs(m_cast, target);

    return damage > 0;
}

bool BattlePetAbilityEffect::Heal(int8 target, int32 heal)
{
    auto battlePet = m_petBattle->GetPet(target);
    if (!battlePet)
        return false;

    int32 health = battlePet->GetCurrentHealth();
    heal = std::max(0, std::min(heal, int32(battlePet->GetMaxHealth()) - health));

    if (HasFailed())
    {
        heal = 0;
        if (m_reportFailAsImmune)
            m_flags = (m_flags & ~PET_BATTLE_EFFECT_FAIL_MASK) | PET_BATTLE_EFFECT_FLAG_IMMUNE;
    }
    else
        m_flags |= PET_BATTLE_EFFECT_FLAG_HEAL;

    SetHealth(target, health + heal);
    return !HasFailed();
}

bool BattlePetAbilityEffect::SetHealth(int8 target, int32 health, bool ignoreUnkillable)
{
    auto battlePet = m_petBattle->GetPet(target);
    // a pet that died from its own ability can't be healed by the rest of it
    if (!battlePet || (!battlePet->IsAlive() && health > 0))
        return false;

    if (!HasFailed())
    {
        health = std::min(health, int32(battlePet->GetMaxHealth()));
        if (health <= 0)
        {
            if (battlePet->IsAlive() && !ignoreUnkillable && m_petBattle->GetState(target, BATTLE_PET_STATE_UNKILLABLE))
                health = 1;
            else if (battlePet->IsAlive())
                m_petBattle->SetOwnState(target, BATTLE_PET_STATE_LAST_HEALTH_BEFORE_DEATH, battlePet->GetCurrentHealth());
        }

        battlePet->SetCurrentHealth(std::max(health, 0));
        m_flags |= PET_BATTLE_EFFECT_FLAG_HIT;
    }

    m_petBattle->SendHealth(m_cast.Caster, target, m_flags, m_effectEntry->Id, m_cast.SourceAura);

    if (battlePet->IsAlive())
    {
        ApplyPassiveAuras(target);

        if (!HasFailed() && !battlePet->GetCurrentHealth())
            Kill(target, false);
    }

    return !HasFailed();
}

// passive abilities of the pet families that depend on the health
void BattlePetAbilityEffect::ApplyPassiveAuras(int8 target)
{
    auto battlePet = m_petBattle->GetPet(target);
    if (!battlePet || !battlePet->IsAlive() || !battlePet->GetCurrentHealth())
        return;

    auto update = [this, target](uint32 ability, bool active)
    {
        auto aura = m_petBattle->GetAura(target, ability);
        if (active && !aura)
            m_petBattle->AddAura(target, target, ability, -1, 1, m_effectEntry ? m_effectEntry->Id : 0);
        else if (!active && aura)
            m_petBattle->RemoveAura(aura, m_effectEntry ? m_effectEntry->Id : 0, target);
    };

    float healthPercent = battlePet->GetCurrentHealth() * 100.0f / battlePet->GetMaxHealth();

    if (m_petBattle->GetOwnState(target, BATTLE_PET_STATE_PASSIVE_BEAST))
        update(BATTLE_PET_ABILITY_BEAST, healthPercent < 50.0f);
    if (m_petBattle->GetOwnState(target, BATTLE_PET_STATE_PASSIVE_FLYING))
        update(BATTLE_PET_ABILITY_FLYING, healthPercent > 50.0f);
    if (m_petBattle->GetOwnState(target, BATTLE_PET_STATE_PASSIVE_ELEMENTAL))
        update(BATTLE_PET_ABILITY_ELEMENTAL, true);
}

void BattlePetAbilityEffect::Kill(int8 target, bool forced)
{
    auto battlePet = m_petBattle->GetPet(target);
    if (!battlePet)
        return;

    if (HasFailed())
    {
        m_petBattle->SendState(m_cast.Caster, target, BATTLE_PET_STATE_IS_DEAD, m_flags, m_effectEntry->Id, m_cast.SourceAura);
        return;
    }

    if (!m_petBattle->KillPet(m_cast.Caster, target, m_effectEntry->Id, m_cast.SourceAura))
        return;

    if (battlePet->GetCurrentHealth())
        SetHealth(target, 0, true);

    m_petBattle->SetOwnState(target, BATTLE_PET_STATE_HAS_CORPSE, 1);

    // an ability that kills its user on purpose prevents these
    if (forced)
        return;

    for (auto&& passive : { std::make_pair(BATTLE_PET_STATE_PASSIVE_MECHANICAL, BATTLE_PET_ABILITY_FAILSAFE), std::make_pair(BATTLE_PET_STATE_PASSIVE_UNDEAD, BATTLE_PET_ABILITY_DAMNED) })
    {
        if (!m_petBattle->GetOwnState(target, passive.first))
            continue;

        // only once per battle
        m_petBattle->SetOwnState(target, passive.first, 0);
        m_petBattle->TriggerAbility(m_cast.Caster, target, passive.second, m_effectEntry->Id, m_cast.SourceAura);
        break;
    }
}

bool BattlePetAbilityEffect::SetState(int8 target, uint32 state, int32 value)
{
    if (state >= BATTLE_PET_MAX_STATES)
        return false;

    if (IsBattlePetControlState(state) && m_petBattle->GetState(target, BATTLE_PET_STATE_RESILITANT))
        m_flags |= PET_BATTLE_EFFECT_FLAG_IMMUNE;

    if (!HasFailed())
        m_petBattle->SetOwnState(target, state, value);

    m_petBattle->SendState(m_cast.Caster, target, state, m_flags, m_effectEntry->Id, m_cast.SourceAura);
    return !HasFailed();
}

bool BattlePetAbilityEffect::AddAura(int8 target, uint32 ability, int32 duration, uint8 maxAllowed)
{
    auto abilityInfo = GetBattlePetAbilityInfo(ability);
    if (!abilityInfo)
        return true;

    if (abilityInfo->IsControl && m_petBattle->GetState(target, BATTLE_PET_STATE_RESILITANT))
        m_flags |= PET_BATTLE_EFFECT_FLAG_IMMUNE;

    m_petBattle->AddAura(m_cast.Caster, target, ability, duration, std::max<uint8>(maxAllowed, 1), m_effectEntry->Id, m_flags, m_cast.SourceAura);
    return !HasFailed();
}

// Abilities that are used twice: the first use gives an aura, the second use removes it for the real effect. Returns true for the second use.
bool BattlePetAbilityEffect::ToggleAura(int8 target)
{
    if (auto aura = m_petBattle->GetAura(target, m_effectEntry->TriggerAbility))
    {
        m_petBattle->RemoveAura(aura, m_effectEntry->Id);
        return true;
    }

    return false;
}

bool BattlePetAbilityEffect::SwapFrontPet(BattlePet* newFrontPet)
{
    return newFrontPet && m_petBattle->SwapActivePet(newFrontPet, m_cast.Caster, m_effectEntry->Id);
}

// -------------------------------------------------------------------------------

bool BattlePetAbilityEffect::HandleHeal()
{
    return Heal(m_target, CalculateHeal(Property(0)));
}

bool BattlePetAbilityEffect::HandleDamage()
{
    return Damage(m_target, CalculateDamage(Property(0)), Property(2) != 0);
}

bool BattlePetAbilityEffect::HandleCatch()
{
    // every failed attempt makes the next one easier
    int32 chance = Property(0) + Property(1) * m_petBattle->GetState(m_target, BATTLE_PET_STATE_INTERNAL_CAPTURE_BOOST);
    bool caught = chance > irand(0, 99);

    m_petBattle->SendCatch(m_cast.Caster, m_target, caught, m_effectEntry->Id, m_cast.SourceAura);

    if (caught)
        m_petBattle->Catch(m_cast.Caster, m_target, m_effectEntry->Id);
    else
        SetState(m_target, BATTLE_PET_STATE_INTERNAL_CAPTURE_BOOST, m_petBattle->GetOwnState(m_target, BATTLE_PET_STATE_INTERNAL_CAPTURE_BOOST) + 1);

    return caught;
}

bool BattlePetAbilityEffect::HandleAura()
{
    return AddAura(m_target, m_effectEntry->TriggerAbility, Property(2) ? Property(2) : 1);
}

bool BattlePetAbilityEffect::HandlePermanentAura()
{
    // the aura that blocks for the whole team lasts until it is used up
    static uint32 const decoyEffect = 564;
    return AddAura(m_target, m_effectEntry->TriggerAbility, Property(2) && m_effectEntry->Id != decoyEffect ? Property(2) : -1);
}

bool BattlePetAbilityEffect::HandleSingleAura()
{
    return AddAura(m_target, m_effectEntry->TriggerAbility, Property(2));
}

bool BattlePetAbilityEffect::HandleLimitedAura()
{
    return AddAura(m_target, m_effectEntry->TriggerAbility, Property(2), Property(3));
}

// the damage grows with every use
bool BattlePetAbilityEffect::HandleRampingDamage()
{
    if (m_petBattle->GetState(m_cast.Caster, BATTLE_PET_STATE_RAMPING_DAMAGE_ID) != int32(m_cast.Ability->Entry->Id))
    {
        m_petBattle->SetOwnState(m_cast.Caster, BATTLE_PET_STATE_RAMPING_DAMAGE_ID, m_cast.Ability->Entry->Id);
        m_petBattle->SetOwnState(m_cast.Caster, BATTLE_PET_STATE_RAMPING_DAMAGE_USES, 0);
    }

    int32 uses = m_petBattle->GetOwnState(m_cast.Caster, BATTLE_PET_STATE_RAMPING_DAMAGE_USES);
    int32 damage = Property(0) + Property(2) * uses;
    if (damage >= Property(3))
    {
        damage = Property(3);
        if (uint32 state = Property(4))
            SetState(m_target, state, 1);
    }

    if (!HasFailed())
        m_petBattle->SetOwnState(m_cast.Caster, BATTLE_PET_STATE_RAMPING_DAMAGE_USES, uses + 1);

    return Damage(m_target, CalculateDamage(damage));
}

bool BattlePetAbilityEffect::HandleDamageWithState()
{
    if (!HasRequiredStates(2, 3))
        return false;

    return Damage(m_target, CalculateDamage(Property(0)));
}

bool BattlePetAbilityEffect::HandleDamageExceptState()
{
    if (uint32 state = Property(3))
        if (m_petBattle->GetState(m_target, state))
            return false;

    return Damage(m_target, CalculateDamage(Property(0)));
}

bool BattlePetAbilityEffect::HandleDamageWithTargetState()
{
    if (!m_petBattle->GetState(m_target, Property(2)))
        return false;

    return Damage(m_target, CalculateDamage(Property(0)));
}

bool BattlePetAbilityEffect::HandleDamageBonusState()
{
    int32 damage = Property(0);
    if (uint32 state = Property(3))
        if (m_petBattle->GetState(m_target, state))
            damage += Property(2);

    return Damage(m_target, CalculateDamage(damage));
}

bool BattlePetAbilityEffect::HandleDamageLowerHealth()
{
    if (!Caster() || !Target() || Caster()->GetCurrentHealth() >= Target()->GetCurrentHealth())
        return false;

    return Damage(m_target, CalculateDamage(Property(0)));
}

bool BattlePetAbilityEffect::HandleDamageMaxHealth()
{
    return Target() && Damage(m_target, GetPercent(Target()->GetMaxHealth(), Property(0)));
}

bool BattlePetAbilityEffect::HandleDamageCasterHealth()
{
    return Caster() && Damage(m_target, GetPercent(Caster()->GetMaxHealth(), Property(0)), true);
}

bool BattlePetAbilityEffect::HandleDamageExecute()
{
    int32 damage = Property(0);
    if (Target() && Target()->GetCurrentHealth() * 100.0f / Target()->GetMaxHealth() < 25.0f)
        damage = AddPercent(damage, Property(2));

    return Damage(m_target, CalculateDamage(damage));
}

bool BattlePetAbilityEffect::HandleDamageSureHit()
{
    bool sureHit = false;
    if (uint32 state = Property(2))
        sureHit |= m_petBattle->GetState(m_cast.Caster, state) != 0;
    if (uint32 state = Property(3))
        sureHit |= m_petBattle->GetState(m_target, state) != 0;

    RollHit(sureHit ? 200 : Property(1));
    return Damage(m_target, CalculateDamage(Property(0)));
}

bool BattlePetAbilityEffect::HandleDamageIfFirst()
{
    return IsCasterFirst() && Damage(m_target, CalculateDamage(Property(0)));
}

bool BattlePetAbilityEffect::HandleDamageIfSecond()
{
    return !IsCasterFirst() && Damage(m_target, CalculateDamage(Property(0)));
}

// an extra hit that isn't shown if it misses
bool BattlePetAbilityEffect::HandleExtraDamage()
{
    int32 damage = CalculateDamage(Property(0));
    if (HasFailed())
        return false;

    Damage(m_target, damage);
    return true;
}

bool BattlePetAbilityEffect::HandleSplitDamage()
{
    return Damage(m_target, CalculateDamage(Property(0) / int32(m_targets.size())));
}

bool BattlePetAbilityEffect::HandleDamageNonLethal()
{
    if (!Target())
        return false;

    return Damage(m_target, std::min(CalculateDamage(Property(0)), int32(Target()->GetCurrentHealth()) - 1));
}

bool BattlePetAbilityEffect::HandleDamageLastHitTaken()
{
    return Damage(m_target, GetPercent(m_petBattle->GetState(m_cast.Caster, BATTLE_PET_STATE_LAST_HIT_TAKEN), Property(0)));
}

// used again on the same target it gives another aura
bool BattlePetAbilityEffect::HandleDamageSwitchAura()
{
    uint32 firstAura = Property(3);
    if (auto aura = m_petBattle->GetAura(m_target, firstAura))
    {
        m_petBattle->RemoveAura(aura, m_effectEntry->Id);
        AddAura(m_target, m_effectEntry->TriggerAbility, Property(4));
    }
    else
        AddAura(m_target, firstAura, Property(2));

    if (Property(1) > 0)
        RollHit(Property(1));

    return Damage(m_target, CalculateDamage(Property(0)));
}

bool BattlePetAbilityEffect::HandleSetState()
{
    return SetState(m_target, Property(0), Property(1));
}

bool BattlePetAbilityEffect::HandleClearState()
{
    uint32 state = Property(0);

    // objects on the battlefield are auras, destroying them has to remove these
    if (state == BATTLE_PET_STATE_IS_OBJECT)
    {
        m_petBattle->RemoveAurasWithState(m_target, state, m_effectEntry->Id);
        return true;
    }

    return SetState(m_target, state, 0);
}

bool BattlePetAbilityEffect::HandleModifyState()
{
    int32 change = Property(1);
    if (Property(2) && Property(3))
        change = irand(Property(2), Property(3));

    uint32 state = Property(0);
    if (state >= BATTLE_PET_MAX_STATES)
        return false;

    return SetState(m_target, state, m_petBattle->GetOwnState(m_target, state) + change);
}

bool BattlePetAbilityEffect::HandleModifyCasterState()
{
    uint32 state = Property(0);
    if (state >= BATTLE_PET_MAX_STATES)
        return false;

    if (uint32 testState = Property(4))
        if (m_petBattle->GetState(m_target, testState) == Property(5))
            return false;

    int32 change = Property(1);
    if (Property(2) && Property(3))
        change = irand(Property(2), Property(3));

    return SetState(m_cast.Caster, state, m_petBattle->GetOwnState(m_cast.Caster, state) + change);
}

bool BattlePetAbilityEffect::HandleHealDamageDealt()
{
    return Heal(m_target, CalculateHeal(GetPercent(m_petBattle->GetState(m_cast.Caster, BATTLE_PET_STATE_LAST_HIT_DEALT), Property(0)), false));
}

bool BattlePetAbilityEffect::HandleHealDamageTaken()
{
    return Heal(m_target, CalculateHeal(GetPercent(m_petBattle->GetState(m_cast.Caster, BATTLE_PET_STATE_LAST_HIT_TAKEN), Property(0)), false));
}

bool BattlePetAbilityEffect::HandleHealPercent()
{
    return Target() && Heal(m_target, CalculateHeal(GetPercent(Target()->GetMaxHealth(), Property(0)), false));
}

// the target pays for it with one of its states
bool BattlePetAbilityEffect::HandleHealWithTargetState()
{
    // only one target pays, the target changes to the caster after that
    if (m_hasHealed || !HasRequiredStates(2, 3))
        return false;
    m_hasHealed = true;

    if (uint32 state = Property(3))
        SetState(m_target, state, 0);

    m_target = m_cast.Caster;
    return Heal(m_target, CalculateHeal(GetPercent(Target()->GetMaxHealth(), Property(0)), false));
}

bool BattlePetAbilityEffect::HandleHealWithState()
{
    if (!HasRequiredStates(2, 3))
        return false;

    return Heal(m_target, CalculateHeal(Property(0)));
}

bool BattlePetAbilityEffect::HandleHealCasterWithState()
{
    if (!HasRequiredStates(2, 3))
        return false;

    m_target = m_cast.Caster;
    return Heal(m_target, CalculateHeal(Property(0)));
}

bool BattlePetAbilityEffect::HandleHealPetType()
{
    if (!Target())
        return false;

    if (Property(2) && Target()->GetFamilty() != Property(2) - 1)
        return false;
    if (Property(3) && Target()->GetFamilty() != Property(3) - 1)
        return true;

    return Heal(m_target, CalculateHeal(Property(0)));
}

bool BattlePetAbilityEffect::HandleEqualizeHealth()
{
    if (!Caster() || !Target())
        return false;

    if (HasFailed())
        return SetHealth(m_cast.Caster, Caster()->GetCurrentHealth());

    int32 health = (int32(Caster()->GetCurrentHealth()) + int32(Target()->GetCurrentHealth())) / 2;
    SetHealth(m_cast.Caster, health);
    SetHealth(m_target, health);
    return true;
}

bool BattlePetAbilityEffect::HandleLoseHealth()
{
    // Jar of Smelly Liquid
    static uint32 const smellyLiquidAbility = 758;

    if (!Target())
        return false;

    int32 percent = m_cast.Ability->Entry->Id == smellyLiquidAbility ? 50 : Property(0);
    return SetHealth(m_target, int32(Target()->GetCurrentHealth()) - GetPercent(Target()->GetMaxHealth(), percent));
}

bool BattlePetAbilityEffect::HandleSetHealthPercent()
{
    if (!Target())
        return false;

    m_flags |= PET_BATTLE_EFFECT_FLAG_HEAL;
    return SetHealth(m_target, GetPercent(Target()->GetMaxHealth(), Property(0)));
}

bool BattlePetAbilityEffect::HandleToggleAuraHeal()
{
    if (HasFailed())
        return Target() && SetHealth(m_target, Target()->GetCurrentHealth());

    if (!ToggleAura(m_target))
        return AddAura(m_target, m_effectEntry->TriggerAbility, Property(2) ? Property(2) : -1);

    return Heal(m_target, CalculateHeal(Property(0)));
}

// the health grows with every round between the two uses
bool BattlePetAbilityEffect::HandleToggleAuraGrowingHeal()
{
    int32 uses = m_petBattle->GetState(m_cast.Caster, Property(1));
    if (!ToggleAura(m_cast.Caster))
        return AddAura(m_cast.Caster, m_effectEntry->TriggerAbility, -1);

    return Heal(m_target, CalculateHeal(Property(0) + Property(3) * std::min(uses, Property(2))));
}

bool BattlePetAbilityEffect::HandleToggleAuraDamage()
{
    if (HasFailed())
        return Target() && SetHealth(m_target, Target()->GetCurrentHealth());

    if (!ToggleAura(m_cast.Caster))
        return AddAura(m_cast.Caster, m_effectEntry->TriggerAbility, Property(2) ? Property(2) : -1);

    return Damage(m_target, CalculateDamage(Property(0)));
}

bool BattlePetAbilityEffect::HandleToggleSideAuraDamage()
{
    if (HasFailed())
        return Target() && SetHealth(m_target, Target()->GetCurrentHealth());

    int8 side = PET_BATTLE_OBJECT_CHALLENGER_SIDE + PetBattle::GetTeamOfObject(m_cast.Caster);
    if (!ToggleAura(side))
        return AddAura(side, m_effectEntry->TriggerAbility, Property(2) ? Property(2) : -1);

    return Damage(m_target, CalculateDamage(Property(0)));
}

bool BattlePetAbilityEffect::HandleRemoveAura()
{
    // most of the time it is certain, a chance of 0 isn't used as one
    int32 chance = Property(0);
    if (chance > 0 && chance <= irand(0, 99))
        return false;

    while (auto aura = m_petBattle->GetAura(m_target, m_effectEntry->TriggerAbility))
        m_petBattle->RemoveAura(aura, m_effectEntry->Id);

    return true;
}

bool BattlePetAbilityEffect::HandleRemoveAllAuras()
{
    if (Property(0))
        m_flags &= ~PET_BATTLE_EFFECT_FLAG_MISS;
    if (HasFailed())
        return false;

    m_petBattle->RemoveAllAuras(m_target);
    return true;
}

bool BattlePetAbilityEffect::HandleRefreshAura()
{
    m_petBattle->RefreshAuras(m_target, m_effectEntry->TriggerAbility, Property(0));
    return true;
}

bool BattlePetAbilityEffect::HandleWeather()
{
    // there is only one weather at a time
    if (!HasFailed())
        m_petBattle->RemoveAllAuras(PET_BATTLE_OBJECT_WEATHER, m_effectEntry->TriggerAbility);

    AddAura(PET_BATTLE_OBJECT_WEATHER, m_effectEntry->TriggerAbility, Property(2));
    return true;
}

// a team can only have one wall
bool BattlePetAbilityEffect::HandleWall()
{
    if (uint32 ability = m_petBattle->GetOwnState(m_target, BATTLE_PET_STATE_BLOCKING_ABILITY))
        if (auto aura = m_petBattle->GetAura(m_target, ability))
            m_petBattle->RemoveAura(aura, m_effectEntry->Id);

    return AddAura(m_target, m_effectEntry->TriggerAbility, -1);
}

bool BattlePetAbilityEffect::HandleAuraIfFirst()
{
    return IsCasterFirst() && AddAura(m_target, m_effectEntry->TriggerAbility, Property(2));
}

bool BattlePetAbilityEffect::HandleAuraWithCasterState()
{
    if (uint32 state = Property(0))
        if (m_petBattle->GetState(m_cast.Caster, state) != Property(1))
            return false;
    if (uint32 state = Property(3))
        if (m_petBattle->GetState(m_cast.Caster, state) != Property(4))
            return false;

    return AddAura(m_target, m_effectEntry->TriggerAbility, Property(2));
}

// The chance only counts while a state has the given value, otherwise the aura is certain.
bool BattlePetAbilityEffect::HandleAuraChanceByState()
{
    bool useChance = false;
    if (uint32 state = Property(1))
        useChance |= m_petBattle->GetState(m_cast.Caster, state) == Property(0);
    if (uint32 state = Property(3))
        useChance |= m_petBattle->GetState(m_target, state) == Property(0);

    RollHit(useChance ? Property(5) : 100);
    return AddAura(m_target, m_effectEntry->TriggerAbility, Property(2));
}

// stuns and similar auras, some pets are immune to them
bool BattlePetAbilityEffect::HandleControlAura()
{
    m_reportFailAsImmune = Property(5) != 0;

    bool immune = Property(4) && HasEarlierFailure();
    if (uint32 state = Property(3))
        immune |= m_petBattle->GetState(m_target, state) == Property(0);

    if (immune)
    {
        if (!m_reportFailAsImmune)
            return false;
        m_flags |= PET_BATTLE_EFFECT_FLAG_IMMUNE;
    }

    return AddAura(m_target, m_effectEntry->TriggerAbility, Property(2));
}

// everything a pet gets at the start of the battle
bool BattlePetAbilityEffect::HandleInitialise()
{
    auto battlePet = Target();
    if (!battlePet)
        return false;

    m_petBattle->SetOwnState(m_target, BATTLE_PET_STATE_START_HEALTH, battlePet->GetCurrentHealth());
    m_petBattle->SetOwnState(m_target, BATTLE_PET_STATE_START_LEVEL, battlePet->GetLevel());

    // Critter: immune to stuns, roots and sleep
    if (m_petBattle->GetOwnState(m_target, BATTLE_PET_STATE_PASSIVE_CRITTER))
        m_petBattle->SetOwnState(m_target, BATTLE_PET_STATE_RESILITANT, 1);

    ApplyPassiveAuras(m_target);

    auto speciesEntry = sBattlePetSpeciesStore.LookupEntry(battlePet->GetSpecies());
    if (speciesEntry && (speciesEntry->Flags & BATTLE_PET_FLAG_ELITE) && battlePet->GetQuality() == ITEM_QUALITY_LEGENDARY)
        AddAura(m_target, BATTLE_PET_ABILITY_ELITE, -1);

    return true;
}

bool BattlePetAbilityEffect::HandleResurrect()
{
    if (!Target())
        return false;

    m_petBattle->SetOwnState(m_target, BATTLE_PET_STATE_IS_DEAD, 0);
    SetHealth(m_target, std::max(1, GetPercent(Target()->GetMaxHealth(), Property(0))));
    m_petBattle->RevivePet(m_cast.Caster, m_target, m_effectEntry->Id, m_cast.SourceAura);
    ApplyPassiveAuras(m_target);
    return true;
}

// ends a death that kept the health of the pet
bool BattlePetAbilityEffect::HandleRevive()
{
    if (!Target() || !Target()->GetCurrentHealth())
        return false;

    m_petBattle->RevivePet(m_cast.Caster, m_target, m_effectEntry->Id, m_cast.SourceAura);
    ApplyPassiveAuras(m_target);
    return true;
}

bool BattlePetAbilityEffect::HandleKill()
{
    uint32 casterImmuneState = Property(1);
    uint32 targetImmuneState = Property(2);

    // the user is only considered dead and comes back with the same health
    if (!casterImmuneState && !targetImmuneState && Property(3))
        return m_petBattle->KillPet(m_cast.Caster, m_target, m_effectEntry->Id, m_cast.SourceAura);

    if (targetImmuneState)
    {
        if (m_petBattle->GetState(m_target, targetImmuneState) || m_petBattle->GetState(m_target, BATTLE_PET_STATE_UNKILLABLE))
            m_flags |= PET_BATTLE_EFFECT_FLAG_IMMUNE;
    }
    else if (casterImmuneState && m_petBattle->GetState(m_cast.Caster, casterImmuneState))
        m_flags |= PET_BATTLE_EFFECT_FLAG_IMMUNE;

    Kill(m_target, true);
    return !HasFailed();
}

bool BattlePetAbilityEffect::HandleLockAbility()
{
    return m_petBattle->LockActiveAbility(m_target, Property(0));
}

bool BattlePetAbilityEffect::HandleUpdatePriority()
{
    m_petBattle->UpdateStats(m_target, m_effectEntry->Id, m_cast.SourceAura);
    m_petBattle->UpdateFirstTeam();
    return true;
}

bool BattlePetAbilityEffect::HandleSwapRandom()
{
    if (HasFailed() || !Target())
        return false;

    BattlePetStore pets;
    m_petBattle->GetTeam(Target()->GetTeamIndex())->GetBackPets(pets);
    return !pets.empty() && m_petBattle->SwapActivePet(pets[urand(0, pets.size() - 1)]);
}

bool BattlePetAbilityEffect::HandleSwapLowestHealth()
{
    if (HasFailed() || !Target())
        return false;

    BattlePetStore pets;
    m_petBattle->GetTeam(Target()->GetTeamIndex())->GetBackPets(pets);
    auto lowest = std::min_element(pets.begin(), pets.end(), [](BattlePet* left, BattlePet* right) { return left->GetCurrentHealth() < right->GetCurrentHealth(); });
    if (lowest != pets.end())
        SwapFrontPet(*lowest);
    return true;
}

bool BattlePetAbilityEffect::HandleSwapHighestHealth()
{
    if (HasFailed() || !Target())
        return false;

    BattlePetStore pets;
    m_petBattle->GetTeam(Target()->GetTeamIndex())->GetBackPets(pets);
    auto highest = std::max_element(pets.begin(), pets.end(), [](BattlePet* left, BattlePet* right) { return left->GetCurrentHealth() < right->GetCurrentHealth(); });
    if (highest != pets.end())
        SwapFrontPet(*highest);
    return true;
}

// the following effects only continue if the condition is met

bool BattlePetAbilityEffect::HandleCheckState()
{
    if (m_petBattle->GetState(m_target, Property(0)) != Property(1))
        m_stop = true;
    return true;
}

bool BattlePetAbilityEffect::HandleCheckFailure()
{
    if (!m_cast.FailedTargets.empty())
        m_stop = true;
    return true;
}

bool BattlePetAbilityEffect::HandleCheckMiss()
{
    if (m_cast.FailedTargets.empty())
        m_stop = true;
    return true;
}
