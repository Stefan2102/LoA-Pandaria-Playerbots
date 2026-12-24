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

#ifndef BATTLE_PET_AURA_H
#define BATTLE_PET_AURA_H

#include "Common.h"

class PetBattle;
class PetBattleEffect;
struct BattlePetAbilityInfo;

// Lies on a pet, on the ground of a team or on the whole battlefield (weather), see PetBattleObjectIndex.
class BattlePetAura
{
public:
    BattlePetAura(PetBattle* petBattle, uint16 id, BattlePetAbilityInfo const* ability, int8 caster, int8 target, int32 duration, uint32 abilityEffect, uint16 sourceAura)
        : m_petBattle(petBattle), m_ability(ability), m_id(id), m_caster(caster), m_target(target), m_duration(duration), m_maxDuration(duration),
        m_abilityEffect(abilityEffect), m_sourceAura(sourceAura) { }

    uint16 GetId() const { return m_id; }
    BattlePetAbilityInfo const* GetAbilityInfo() const { return m_ability; }
    uint32 GetAbility() const;
    int8 GetCaster() const { return m_caster; }
    int8 GetTarget() const { return m_target; }
    int32 GetDuration() const { return m_duration; }
    int32 GetTurn() const { return m_turn; }
    int32 GetCharges() const { return m_charges; }
    bool HasExpired() const { return m_expired; }

    void OnApply();
    void Process();
    void Refresh(int32 duration, uint32 flags);
    void Remove(uint32 abilityEffect, int8 source);
    void UseCharge() { --m_charges; }

private:
    void ModifyStates(bool apply, int8 source);
    void Expire(int8 source);
    void Send(PetBattleEffect const& effect);

    PetBattle* m_petBattle;                         // parent pet battle
    BattlePetAbilityInfo const* m_ability;
    uint16 m_id;                                    // unique in the battle
    int8 m_caster;
    int8 m_target;
    int32 m_turn = 1;
    int32 m_duration;                               // rounds remaining, -1 if it stays until it is removed
    int32 m_maxDuration;
    int32 m_charges = -1;                           // attacks it can still block, -1 if it doesn't block any
    uint32 m_abilityEffect;                         // effect that applied the aura
    uint16 m_sourceAura;                            // aura that applied this one
    bool m_expired = false;                         // it only gets deleted at the end of the round
};

#endif // !BATTLE_PET_AURA_H
