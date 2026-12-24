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

#include "BattlePetAura.h"
#include "PetBattle.h"

uint32 BattlePetAura::GetAbility() const
{
    return m_ability->Entry->Id;
}

void BattlePetAura::ModifyStates(bool apply, int8 source)
{
    // the states come from the effect that applied the aura and go with the aura
    uint32 abilityEffect = apply ? m_abilityEffect : 0;
    uint16 sourceAura = apply ? 0 : m_id;

    for (auto&& stateEntry : m_ability->States)
    {
        int32 value = int32(stateEntry->Value);
        m_petBattle->SetOwnState(m_target, stateEntry->StateId, m_petBattle->GetOwnState(m_target, stateEntry->StateId) + (apply ? value : -value));
        m_petBattle->SendState(source, m_target, stateEntry->StateId, PET_BATTLE_EFFECT_FLAG_NONE, abilityEffect, sourceAura);

        if (stateEntry->StateId == BATTLE_PET_STATE_MAX_HEALTH_PCT)
            m_petBattle->UpdateMaxHealth(source, m_target, abilityEffect, sourceAura);
    }
}

void BattlePetAura::OnApply()
{
    for (auto&& stateEntry : m_ability->States)
        if (stateEntry->StateId == BATTLE_PET_STATE_BLOCKED_ATTACKS)
            m_charges = int32(stateEntry->Value);

    ModifyStates(true, m_caster);
}

void BattlePetAura::Process()
{
    PetBattleCast cast;
    cast.Ability = m_ability;
    cast.Caster = m_caster;
    cast.AuraTarget = m_target;
    cast.SourceAura = m_id;
    cast.Triggered = (m_ability->Entry->Flags & BATTLE_PET_ABILITY_FLAG_NO_PROCS) != 0;

    // an ability with a single turn does the same every round
    bool everyTurn = m_ability->Turns.size() == 1 || m_ability->MaxDuration == 1;
    for (auto&& turn : m_ability->Turns)
        if (everyTurn || int32(turn.Entry->Duration) == m_turn)
            if (!turn.Entry->HasProcType || turn.Entry->ProcType == PET_BATTLE_ABILITY_PROC_ON_TURN)
                m_petBattle->ExecuteTurn(cast, turn);

    // one of its own effects can have removed it already
    if (m_expired)
        return;

    // notify client of aura update
    PetBattleEffect effect(PET_BATTLE_EFFECT_AURA_CHANGE, m_caster);
    effect.SetSourceAura(m_sourceAura);
    effect.UpdateAura(m_target, m_id, GetAbility(), m_duration, m_turn);
    Send(effect);

    if (m_duration != -1 && m_turn > m_maxDuration)
    {
        // the client removes the aura without being told
        Expire(m_caster);
        return;
    }

    m_turn++;
    if (m_duration != -1)
        m_duration--;
}

void BattlePetAura::Refresh(int32 duration, uint32 flags)
{
    // it is as good as new
    if (m_duration == m_maxDuration)
        return;

    if (!(flags & PET_BATTLE_EFFECT_FAIL_MASK))
    {
        m_turn = 1;
        m_duration = duration;
        m_maxDuration = duration;
    }

    PetBattleEffect effect = m_petBattle->CreateEffect(PET_BATTLE_EFFECT_AURA_CHANGE, m_caster, flags | PET_BATTLE_EFFECT_FLAG_REFRESH, m_abilityEffect, m_sourceAura);
    effect.UpdateAura(m_target, m_id, GetAbility(), duration, 0);
    Send(effect);
}

void BattlePetAura::Remove(uint32 abilityEffect, int8 source)
{
    if (m_expired)
        return;

    if (source == PET_BATTLE_OBJECT_NONE)
        source = m_caster;

    // An aura that is removed by the effect that applied it comes to its end, everything that follows belongs to the aura.
    // The traps that lie on the ground of a team are removed by another effect.
    static uint32 const minefieldEffect = 1331;
    static uint32 const boobyTrappedPresentsEffect = 2423;

    bool isNested = (abilityEffect == m_abilityEffect && m_petBattle->GetPet(m_target)) || abilityEffect == minefieldEffect || abilityEffect == boobyTrappedPresentsEffect;
    if (isNested)
        m_petBattle->EnterStack();

    // notify client of aura removal
    PetBattleEffect effect = m_petBattle->CreateEffect(PET_BATTLE_EFFECT_AURA_REMOVE, source, PET_BATTLE_EFFECT_FLAG_NONE,
        abilityEffect ? abilityEffect : m_abilityEffect, isNested ? m_id : m_sourceAura);
    effect.UpdateAura(m_target, m_id, GetAbility(), m_duration, m_turn);
    Send(effect);

    Expire(source);

    if (isNested)
        m_petBattle->LeaveStack();
}

// the client doesn't know the auras of passive abilities
void BattlePetAura::Send(PetBattleEffect const& effect)
{
    if (!(m_ability->Entry->Flags & BATTLE_PET_ABILITY_FLAG_HIDDEN))
        m_petBattle->AddEffect(effect);
}

void BattlePetAura::Expire(int8 source)
{
    m_expired = true;

    // cast any removal procs the ability might have
    m_petBattle->Cast(m_caster, m_ability, 0, PET_BATTLE_ABILITY_PROC_ON_AURA_REMOVED, true, m_id, m_target);

    ModifyStates(false, source);
}
