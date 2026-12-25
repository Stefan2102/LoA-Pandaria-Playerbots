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

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "CreatureTextMgr.h"
#include "Containers.h"

enum
{
    // "Now This is Ram Racing... Almost" and "Bark for ..." quests
    SPELL_RENTAL_RACING_RAM                 = 43883,
    SPELL_RAM_LEVEL_NEUTRAL                 = 43310,
    SPELL_RAM_TROT                          = 42992,
    SPELL_RAM_CANTER                        = 42993,
    SPELL_RAM_GALLOP                        = 42994,
    SPELL_RAM_FATIGUE                       = 43052,
    SPELL_EXHAUSTED_RAM                     = 43332,
    SPELL_BREWFEST_QUEST_SPEED_BUNNY_GREEN  = 43345,
    SPELL_BREWFEST_QUEST_SPEED_BUNNY_YELLOW = 43346,
    SPELL_BREWFEST_QUEST_SPEED_BUNNY_RED    = 43347,

    // There and Back Again quest
    SPELL_RAMMSTEIN_SWIFT_WORK_RAM          = 43880,
    SPELL_CREATE_TICKETS                    = 44501,

    // Drunken Stupor achievement
    SPELL_SYNTHEBREW_GOGGLES                = 65607,

    // "Bark for..." quests
    NPC_DND_BREWFEST_BARKER_BUNNY_1         = 24202,
    NPC_DND_BREWFEST_BARKER_BUNNY_2         = 24203,
    NPC_DND_BREWFEST_BARKER_BUNNY_3         = 24204,
    NPC_DND_BREWFEST_BARKER_BUNNY_4         = 24205,
    QUEST_BARK_FOR_THE_BARLEYBREWS          = 11293,
    QUEST_BARK_FOR_THE_THUNDERBREWS         = 11294,
    QUEST_BARK_FOR_DROHNS_DISTILLERY        = 11407,
    QUEST_BARK_FOR_TCHALIS_VOODOO_BREWERY   = 11408,
    SAY_BARKER_BUNNY_BARLEYBREWS            = 0,
    SAY_BARKER_BUNNY_THUNDERBREWS           = 1,
    SAY_BARKER_BUNNY_DROHNS_DISTILLERY      = 2,
    SAY_BARKER_BUNNY_TCHALIS_VOODOO_BREWERY = 3,
    SPLEL_QUEST_COMPLETE_THEBARLEYBREWS     = 47134,

};

// 42924 - Giddyup!
class spell_brewfest_giddyup : public AuraScript
{
    PrepareAuraScript(spell_brewfest_giddyup);

    void OnChange(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        if (!target)
            return;

        if (!target->HasAura(SPELL_RENTAL_RACING_RAM) && !target->HasAura(SPELL_RAMMSTEIN_SWIFT_WORK_RAM))
        {
            target->RemoveAura(GetId());
            return;
        }

        if (target->HasAura(SPELL_EXHAUSTED_RAM))
            return;

        switch (GetStackAmount())
        {
            case 1:
                target->RemoveAura(SPELL_RAM_LEVEL_NEUTRAL);
                target->RemoveAura(SPELL_RAM_CANTER);
                target->CastSpell(target, SPELL_RAM_TROT, true);
                break;
            case 6:
                target->RemoveAura(SPELL_RAM_TROT);
                target->RemoveAura(SPELL_RAM_GALLOP);
                target->CastSpell(target, SPELL_RAM_CANTER, true);
                break;
            case 11:
                target->RemoveAura(SPELL_RAM_CANTER);
                target->CastSpell(target, SPELL_RAM_GALLOP, true);
                break;
            default:
                break;
        }

        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_DEFAULT)
        {
            target->RemoveAura(SPELL_RAM_TROT);
            target->CastSpell(target, SPELL_RAM_LEVEL_NEUTRAL, true);
        }
    }

    void OnPeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        if (!target)
            return;

        target->RemoveAuraFromStack(GetId());
    }

    void Register()
    {
        AfterEffectApply += AuraEffectApplyFn(spell_brewfest_giddyup::OnChange, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_CHANGE_AMOUNT_MASK);
        OnEffectRemove += AuraEffectRemoveFn(spell_brewfest_giddyup::OnChange, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_CHANGE_AMOUNT_MASK);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_brewfest_giddyup::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 42992 - Ram - Trot
// 42993 - Ram - Canter
// 42994 - Ram - Gallop
// 43310 - Ram Level - Neutral
class spell_brewfest_ram : public AuraScript
{
    PrepareAuraScript(spell_brewfest_ram);

    void OnPeriodic(AuraEffect const* aurEff)
    {
        Unit* target = GetTarget();
        if (!target)
            return;

        if (target->HasAura(SPELL_EXHAUSTED_RAM))
            return;

        switch (GetId())
        {
            case SPELL_RAM_LEVEL_NEUTRAL:
                if (Aura* aura = target->GetAura(SPELL_RAM_FATIGUE))
                    aura->ModStackAmount(-4);

                break;
            case SPELL_RAM_TROT:
                if (Aura* aura = target->GetAura(SPELL_RAM_FATIGUE))
                    aura->ModStackAmount(-2);

                if (aurEff->GetTickNumber() == 4)
                    target->CastSpell(target, SPELL_BREWFEST_QUEST_SPEED_BUNNY_GREEN, true);

                break;
            case SPELL_RAM_CANTER:
                target->CastCustomSpell(SPELL_RAM_FATIGUE, SPELLVALUE_AURA_STACK, 1, target, TRIGGERED_FULL_MASK);
                if (aurEff->GetTickNumber() == 8)
                    target->CastSpell(target, SPELL_BREWFEST_QUEST_SPEED_BUNNY_YELLOW, true);

                break;
            case SPELL_RAM_GALLOP:
                target->CastCustomSpell(SPELL_RAM_FATIGUE, SPELLVALUE_AURA_STACK, target->HasAura(SPELL_RAM_FATIGUE) ? 4 : 5, target, TRIGGERED_FULL_MASK);
                if (aurEff->GetTickNumber() == 8)
                    target->CastSpell(target, SPELL_BREWFEST_QUEST_SPEED_BUNNY_RED, true);

                break;
            default:
                break;
        }
    }

    void Register()
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_brewfest_ram::OnPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 43052 - Ram Fatigue
class spell_brewfest_ram_fatigue : public AuraScript
{
    PrepareAuraScript(spell_brewfest_ram_fatigue);

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        if (!target)
            return;

        if (GetStackAmount() >= 100)
        {
            target->RemoveAura(SPELL_RAM_LEVEL_NEUTRAL);
            target->RemoveAura(SPELL_RAM_TROT);
            target->RemoveAura(SPELL_RAM_CANTER);
            target->RemoveAura(SPELL_RAM_GALLOP);

            target->CastSpell(target, SPELL_EXHAUSTED_RAM, true);
        }
    }

    void Register()
    {
        AfterEffectApply += AuraEffectApplyFn(spell_brewfest_ram_fatigue::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
    }
};

// 43450 - Brewfest - apple trap - friendly DND
class spell_brewfest_apple_trap : public AuraScript
{
    PrepareAuraScript(spell_brewfest_apple_trap);

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAura(SPELL_RAM_FATIGUE);
    }

    void Register()
    {
        OnEffectApply += AuraEffectApplyFn(spell_brewfest_apple_trap::OnApply, EFFECT_0, SPELL_AURA_FORCE_REACTION, AURA_EFFECT_HANDLE_REAL);
    }
};

// 43662 - Brewfest - Throw Keg - Player - DND
class spell_brewfest_throw_keg_player : public SpellScript
{
    PrepareSpellScript(spell_brewfest_throw_keg_player);

    void HandleHit(SpellEffIndex)
    {
        Player* player = GetCaster()->ToPlayer();
        if (!player)
            return;

        Aura* rammsteinAura = player->GetAura(SPELL_RAMMSTEIN_SWIFT_WORK_RAM);
        // Not blizzlike but I don't want to change all the conditions, may be at next year...if this shit will show signs of life
        if (!rammsteinAura)
            rammsteinAura = player->GetAura(SPELL_RENTAL_RACING_RAM);

        if (!rammsteinAura)
            return;

        rammsteinAura->SetDuration(rammsteinAura->GetDuration() + 30 * IN_MILLISECONDS);

        player->CastSpell(player, SPELL_CREATE_TICKETS, true);
    }

    void Register()
    {
        OnEffectHitTarget += SpellEffectFn(spell_brewfest_throw_keg_player::HandleHit, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

enum CreateEmptyBrewBottle
{
    SPELL_BOTM_CREATE_EMPTY_BREW_BOTTLE    = 51655
};

// 42254, 42255, 42256, 42257, 42258, 42259, 42260, 42261, 42263, 42264, 43959, 43961 - Weak Alcohol
class spell_brewfest_botm_weak_alcohol : public SpellScript
{
    PrepareSpellScript(spell_brewfest_botm_weak_alcohol);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        if (!sSpellMgr->GetSpellInfo(SPELL_BOTM_CREATE_EMPTY_BREW_BOTTLE))
            return false;
        return true;
    }

    void HandleAfterCast()
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_BOTM_CREATE_EMPTY_BREW_BOTTLE, true);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_brewfest_botm_weak_alcohol::HandleAfterCast);
    }
};

enum EmptyBottleThrow
{
    SPELL_BOTM_EMPTY_BOTTLE_THROW_IMPACT_CREATURE    = 51695,   // Just unit, not creature
    SPELL_BOTM_EMPTY_BOTTLE_THROW_IMPACT_GROUND      = 51697
};

// 51694 - BOTM - Empty Bottle Throw - Resolve
class spell_brewfest_botm_empty_bottle_throw_resolve : public SpellScript
{
    PrepareSpellScript(spell_brewfest_botm_empty_bottle_throw_resolve);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        if (!sSpellMgr->GetSpellInfo(SPELL_BOTM_EMPTY_BOTTLE_THROW_IMPACT_CREATURE) ||
            !sSpellMgr->GetSpellInfo(SPELL_BOTM_EMPTY_BOTTLE_THROW_IMPACT_GROUND))
            return false;
        return true;
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();

        if (Unit* target = GetHitUnit())
            caster->CastSpell(target, SPELL_BOTM_EMPTY_BOTTLE_THROW_IMPACT_CREATURE, true);
        else
            caster->CastSpell(GetHitDest()->GetPosition(), SPELL_BOTM_EMPTY_BOTTLE_THROW_IMPACT_GROUND, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_brewfest_botm_empty_bottle_throw_resolve::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

enum MetoksBubbleBock
{
    SPELL_BOTM_BUBBLE_BREW_TRIGGER_MISSILE    = 50072
};

// 49822 - Bloated
class spell_brewfest_botm_bloated : public AuraScript
{
    PrepareAuraScript(spell_brewfest_botm_bloated);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        if (!sSpellMgr->GetSpellInfo(SPELL_BOTM_BUBBLE_BREW_TRIGGER_MISSILE))
            return false;
        return true;
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_BOTM_BUBBLE_BREW_TRIGGER_MISSILE, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_brewfest_botm_bloated::AfterRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

enum BlackrockLager
{
    SPELL_BOTM_BELCH_FIRE_VISUAL    = 49737
};

// 49738 - Internal Combustion
class spell_brewfest_botm_internal_combustion : public AuraScript
{
    PrepareAuraScript(spell_brewfest_botm_internal_combustion);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        if (!sSpellMgr->GetSpellInfo(SPELL_BOTM_BELCH_FIRE_VISUAL))
            return false;
        return true;
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_BOTM_BELCH_FIRE_VISUAL, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_brewfest_botm_internal_combustion::AfterRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

enum BinaryBrew
{
    SPELL_LEARN_GNOMISH_BINARY      = 50242,
    SPELL_LEARN_GOBLIN_BINARY       = 50246
};

// 50243 - Teach Language
class spell_brewfest_botm_teach_language : public SpellScript
{
    PrepareSpellScript(spell_brewfest_botm_teach_language);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        if (!sSpellMgr->GetSpellInfo(SPELL_LEARN_GNOMISH_BINARY) ||
            !sSpellMgr->GetSpellInfo(SPELL_LEARN_GOBLIN_BINARY))
            return false;
        return true;
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Player* caster = GetCaster()->ToPlayer())
            caster->CastSpell(caster, caster->GetTeam() == ALLIANCE ? SPELL_LEARN_GNOMISH_BINARY : SPELL_LEARN_GOBLIN_BINARY, true);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_brewfest_botm_teach_language::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

enum WildWinterPilsner
{
    SPELL_BOTM_UNLEASH_THE_BEAST    = 50099
};

// 50098 - The Beast Within
class spell_brewfest_botm_the_beast_within : public AuraScript
{
    PrepareAuraScript(spell_brewfest_botm_the_beast_within);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        if (!sSpellMgr->GetSpellInfo(SPELL_BOTM_UNLEASH_THE_BEAST))
            return false;
        return true;
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_BOTM_UNLEASH_THE_BEAST);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_brewfest_botm_the_beast_within::AfterRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

enum IzzardsEverFlavor
{
    SPELL_BOTM_BELCH_BREW_BELCH_VISUAL    = 49860
};

// 49864 - Gassy
class spell_brewfest_botm_gassy : public AuraScript
{
    PrepareAuraScript(spell_brewfest_botm_gassy);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        if (!sSpellMgr->GetSpellInfo(SPELL_BOTM_BELCH_BREW_BELCH_VISUAL))
            return false;
        return true;
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_BOTM_BELCH_BREW_BELCH_VISUAL, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_brewfest_botm_gassy::AfterRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

enum StranglethornBrew
{
    SPELL_BOTM_JUNGLE_BREW_VISION_EFFECT    = 50010
};

// 49962 - Jungle Madness!
class spell_brewfest_botm_jungle_madness : public SpellScript
{
    PrepareSpellScript(spell_brewfest_botm_jungle_madness);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        if (!sSpellMgr->GetSpellInfo(SPELL_BOTM_JUNGLE_BREW_VISION_EFFECT))
            return false;
        return true;
    }

    void HandleAfterCast()
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_BOTM_JUNGLE_BREW_VISION_EFFECT, true);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_brewfest_botm_jungle_madness::HandleAfterCast);
    }
};

class at_brewfest_bark : public AreaTriggerScript
{
public:
    at_brewfest_bark() : AreaTriggerScript("at_brewfest_bark") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* trigger) override
    {
        if (!player->HasAura(SPELL_RENTAL_RACING_RAM))
            return false;

        uint32 text;
        if (player->GetQuestStatus(QUEST_BARK_FOR_THE_BARLEYBREWS) == QUEST_STATUS_INCOMPLETE)
            text = SAY_BARKER_BUNNY_BARLEYBREWS;
        else if (player->GetQuestStatus(QUEST_BARK_FOR_THE_THUNDERBREWS) == QUEST_STATUS_INCOMPLETE)
            text = SAY_BARKER_BUNNY_THUNDERBREWS;
        else if (player->GetQuestStatus(QUEST_BARK_FOR_DROHNS_DISTILLERY) == QUEST_STATUS_INCOMPLETE)
            text = SAY_BARKER_BUNNY_DROHNS_DISTILLERY;
        else if (player->GetQuestStatus(QUEST_BARK_FOR_TCHALIS_VOODOO_BREWERY) == QUEST_STATUS_INCOMPLETE)
            text = SAY_BARKER_BUNNY_TCHALIS_VOODOO_BREWERY;
        else
            return false;

        Creature* bunny = nullptr;
        for (auto id : { NPC_DND_BREWFEST_BARKER_BUNNY_1, NPC_DND_BREWFEST_BARKER_BUNNY_2, NPC_DND_BREWFEST_BARKER_BUNNY_3, NPC_DND_BREWFEST_BARKER_BUNNY_4 })
            if (bunny = player->FindNearestCreature(id, 50.0f))
                break;

        if (!bunny)
            return false;

        player->KilledMonsterCredit(bunny->GetEntry(), bunny->GetGUID());
        sCreatureTextMgr->SendChat(bunny, text, 0, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_NORMAL, 0, TEAM_OTHER, false, player);

        // FIXME
        if (text == SAY_BARKER_BUNNY_BARLEYBREWS)
        {
            if (Quest const* quest = sObjectMgr->GetQuestTemplate(QUEST_BARK_FOR_THE_BARLEYBREWS))
            {
                bool done = true;
                for (auto const& objective : quest->Objectives)
                    if (!player->IsQuestObjectiveComplete(quest, objective))
                        done = false;

                if (done)
                    player->CastSpell(player, SPLEL_QUEST_COMPLETE_THEBARLEYBREWS, true);
            }
        }

        return false;
    }
};

enum
{
    // Creature
    NPC_BREW_OF_THE_MONTH_CLUB              = 27487,

    // Quest
    QUEST_BREW_OF_THE_MONTH_CLUB_A          = 12278,
    QUEST_BREW_OF_THE_MONTH_CLUB_H          = 12306,
    QUEST_BREW_OF_THE_MONTH_CLUB_A_2        = 12420,
    QUEST_BREW_OF_THE_MONTH_CLUB_H_2        = 12421,
    QUEST_BREWFEST_BOTM_JANUARY_FIRST       = 14974,
    QUEST_BREWFEST_BOTM_FEBRUARY_FIRST      = 14975,
    QUEST_BREWFEST_BOTM_MARCH_FIRST         = 14976,
    QUEST_BREWFEST_BOTM_APRIL_FIRST         = 14977,
    QUEST_BREWFEST_BOTM_MAY_FIRST           = 14978,
    QUEST_BREWFEST_BOTM_JUNE_FIRST          = 14979,
    QUEST_BREWFEST_BOTM_JULY_FIRST          = 14980,
    QUEST_BREWFEST_BOTM_AUGUST_FIRST        = 14981,
    QUEST_BREWFEST_BOTM_SEPTEMBER_FIRST     = 14982,
    QUEST_BREWFEST_BOTM_OCTOBER_FIRST       = 14983,
    QUEST_BREWFEST_BOTM_NOVEMBER_FIRST      = 14984,
    QUEST_BREWFEST_BOTM_DECEMBER_FIRST      = 14985,
    QUEST_BREWFEST_BOTM_JANUARY_SEASONAL    = 14986,
    QUEST_BREWFEST_BOTM_FEBRUARY_SEASONAL   = 14987,
    QUEST_BREWFEST_BOTM_MARCH_SEASONAL      = 14988,
    QUEST_BREWFEST_BOTM_APRIL_SEASONAL      = 14989,
    QUEST_BREWFEST_BOTM_MAY_SEASONAL        = 14990,
    QUEST_BREWFEST_BOTM_JUNE_SEASONAL       = 14991,
    QUEST_BREWFEST_BOTM_JULY_SEASONAL       = 14992,
    QUEST_BREWFEST_BOTM_AUGUST_SEASONAL     = 14993,
    QUEST_BREWFEST_BOTM_SEPTEMBER_SEASONAL  = 14994,
    QUEST_BREWFEST_BOTM_OCTOBER_SEASONAL    = 14995,
    QUEST_BREWFEST_BOTM_NOVEMBER_SEASONAL   = 14996,
    QUEST_BREWFEST_BOTM_DECEMBER_SEASONAL   = 14997,

    // MailTemplate
    MAIL_TEMPLATE_BOTM_JANUARY_1            = 197,
    MAIL_TEMPLATE_BOTM_FEBRUARY_1           = 198,
    MAIL_TEMPLATE_BOTM_MARCH_1              = 199,
    MAIL_TEMPLATE_BOTM_APRIL_1              = 200,
    MAIL_TEMPLATE_BOTM_MAY_1                = 201,
    MAIL_TEMPLATE_BOTM_JUNE_1               = 202,
    MAIL_TEMPLATE_BOTM_JULY_1               = 203,
    MAIL_TEMPLATE_BOTM_AUGUST_1             = 204,
    MAIL_TEMPLATE_BOTM_SEPTEMBER_1          = 205,
    MAIL_TEMPLATE_BOTM_OCTOBER_1            = 206,
    MAIL_TEMPLATE_BOTM_NOVEMBER_1           = 207,
    MAIL_TEMPLATE_BOTM_DECEMBER_1           = 208,
    MAIL_TEMPLATE_BOTM_JANUARY_2            = 212,
    MAIL_TEMPLATE_BOTM_FEBRUARY_2           = 213,
    MAIL_TEMPLATE_BOTM_MARCH_2              = 214,
    MAIL_TEMPLATE_BOTM_APRIL_2              = 215,
    MAIL_TEMPLATE_BOTM_MAY_2                = 216,
    MAIL_TEMPLATE_BOTM_JUNE_2               = 217,
    MAIL_TEMPLATE_BOTM_JULY_2               = 218,
    MAIL_TEMPLATE_BOTM_AUGUST_2             = 219,
    MAIL_TEMPLATE_BOTM_SEPTEMBER_2          = 220,
    MAIL_TEMPLATE_BOTM_OCTOBER_2            = 221,
    MAIL_TEMPLATE_BOTM_NOVEMBER_2           = 222,
    MAIL_TEMPLATE_BOTM_DECEMBER_2           = 223,
};

// 50 51 52 53 54 55 56 57 58 59 60 61
class event_brewfest_month : GameEventScript
{
    public:
        event_brewfest_month(char const* name, std::pair<uint32, uint32> mailTemplates, std::pair<uint32, uint32> quests)
            : GameEventScript(name)
            , mailTemplateFirstID(mailTemplates.first)
            , mailTemplateSecondID(mailTemplates.second)
            , questFirstID(quests.first)
            , questSeasonalID(quests.second)
        { }

        void OnStarted() override
        {
            // Send mail to all online players
            CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
            for (auto&& session : sWorld->GetAllSessions())
                if (Player* player = session.second->GetPlayer())
                    SendMail(player, trans);
            CharacterDatabase.CommitTransaction(trans);
        }

        void FillWorldStates(Player* player, WorldStateBuilder& /*builder*/) override
        {
            if (IsEligible(player))
            {
                CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
                SendMail(player, trans);
                CharacterDatabase.CommitTransaction(trans);
            }
        }

    private:
        uint32 mailTemplateFirstID;
        uint32 mailTemplateSecondID;
        uint32 questFirstID;
        uint32 questSeasonalID;

        void SendMail(Player* player, CharacterDatabaseTransaction trans)
        {
            if (IsEligible(player))
            {
                // Send a different mail for the first year
                uint32 mailTemplate = mailTemplateSecondID;
                if (!player->IsQuestRewarded(questFirstID))
                {
                    player->CompleteQuest(questFirstID);
                    mailTemplate = mailTemplateFirstID;
                }
                player->CompleteQuest(questSeasonalID);
                MailDraft(mailTemplate).SendMailTo(trans, player, MailSender(MAIL_CREATURE, NPC_BREW_OF_THE_MONTH_CLUB), MAIL_CHECK_MASK_HAS_BODY, 0);
            }
        }

        bool IsEligible(Player* player)
        {
            // Not member of the club
            if (!player->IsQuestRewarded(QUEST_BREW_OF_THE_MONTH_CLUB_A) &&
                !player->IsQuestRewarded(QUEST_BREW_OF_THE_MONTH_CLUB_H) &&
                !player->IsQuestRewarded(QUEST_BREW_OF_THE_MONTH_CLUB_A_2) &&
                !player->IsQuestRewarded(QUEST_BREW_OF_THE_MONTH_CLUB_H_2))
                return false;

            // Has already received a brew this month
            if (player->IsQuestRewarded(questSeasonalID))
                return false;

            return true;
        }
};

// ---------------------------------------------------------------------------------------------------------------------
// Dark Iron attack on the Brewfest camps. Mole machines bring dwarves who empty the festive kegs. Players drink a free
// sampler and throw the mug at them. If one keg still holds brew after four minutes, the camp has won and the wreckage
// of a mole machine stays behind. The next attack follows half an hour after the last one began.
// ---------------------------------------------------------------------------------------------------------------------
enum BrewfestDarkIronAttack
{
    NPC_BREWFEST_GENERATOR                  = 23703,
    NPC_BREWFEST_DWARF_GUZZLER              = 23709,
    NPC_BREWFEST_MOLE_MACHINE_BUNNY         = 23894,
    NPC_BREWFEST_REVELER                    = 24484,
    NPC_BREWFEST_DARK_IRON_HERALD           = 24536,
    NPC_BREWFEST_STOUT                      = 24108,
    NPC_BREWFEST_KEG_BARLEYBREW             = 23700,
    NPC_BREWFEST_KEG_THUNDERBREW            = 23702,
    NPC_BREWFEST_KEG_GORDOK                 = 23706,
    NPC_BREWFEST_KEG_DROHN                  = 24372,
    NPC_BREWFEST_KEG_TCHALI                 = 24373,
    NPC_BREWFEST_BARKER_THUNDERBREW         = 23684,
    NPC_BREWFEST_BARKER_GORDOK              = 23685,
    NPC_BREWFEST_BARKER_DROHN               = 24492,
    NPC_BREWFEST_BARKER_TCHALI              = 24493,

    GO_BREWFEST_SUPER_BREW_STEIN            = 186478,
    GO_BREWFEST_MOLE_MACHINE                = 188508,

    ITEM_BREWFEST_SAMPLER                   = 33096,

    SPELL_BREWFEST_KEG_MARKER               = 42761,
    SPELL_BREWFEST_REVELER_CHUCKS_MUG       = 42535,    // the mug lands as a new sampler in the bags of whoever catches it
    SPELL_BREWFEST_KNOCK_DOWN_POWER_UP      = 42695,    // the mugs that fly around a player with a super brew
    SPELL_BREWFEST_DRUNKEN_MASTER           = 42696,
    SPELL_BREWFEST_THROW_MUG                = 65039,
    SPELL_BREWFEST_STOUT_CREDIT             = 47173,
    SPELL_BREWFEST_PLAYERS_WON_A            = 48145,
    SPELL_BREWFEST_PLAYERS_WON_H            = 49318,

    WORLD_STATE_BREWFEST_DWARVES_BEATEN     = 3151,     // the herald reads the number out

    SAY_GUZZLER_ARRIVE                      = 0,
    SAY_REVELER_ALARM                       = 0,
    SAY_HERALD_ATTACK                       = 0,
    SAY_HERALD_SONG                         = 1,
    SAY_HERALD_RETREAT                      = 2,
    SAY_HERALD_VICTORY                      = 3,

    DATA_BREWFEST_KEG_DRAINED               = 1,        // sips taken out of a keg
    DATA_BREWFEST_KEG_ATTACK                = 2,        // 1 = the attack begins, 0 = it is over
    DATA_BREWFEST_DWARF_BEATEN              = 3,
    DATA_BREWFEST_KEGS_EMPTY                = 4,
    DATA_BREWFEST_LEAVE                     = 5,
    DATA_BARKER_ATTACK_BEGINS               = 3,        // these two are answered by the barkers' own scripts
    DATA_BARKER_ATTACK_ENDS                 = 4,

    BREWFEST_KEG_SIPS                       = 30,

    EVENT_BREWFEST_ATTACK_BEGIN             = 1,
    EVENT_BREWFEST_ATTACK_WON,
    EVENT_BREWFEST_MOLE_MACHINE,
    EVENT_BREWFEST_SUPER_BREW,
    EVENT_BREWFEST_PICK_UP_BREW,
    EVENT_BREWFEST_CHUCK_MUGS,
    EVENT_BREWFEST_SONG,
    EVENT_BREWFEST_MACHINE_OPENS,
    EVENT_BREWFEST_DWARVES_LEAVE_MACHINE,
    EVENT_BREWFEST_MACHINE_GONE,
    EVENT_BREWFEST_FIND_KEG,
    EVENT_BREWFEST_DRINK,
    EVENT_BREWFEST_SHOVE_PLAYERS,

    POINT_BREWFEST_KEG                      = 1
};

constexpr float  BREWFEST_CAMP_RANGE        = 200.0f;
constexpr float  BREWFEST_ARRIVAL_RANGE     = 20.0f;
constexpr float  BREWFEST_CROWD_RANGE       = 100.0f;
constexpr uint32 BREWFEST_ATTACK_TIME       = 4 * MINUTE * IN_MILLISECONDS;
constexpr uint32 BREWFEST_ATTACK_INTERVAL   = 30 * MINUTE * IN_MILLISECONDS;

static std::list<uint32> const BrewfestKegs    = { NPC_BREWFEST_KEG_BARLEYBREW, NPC_BREWFEST_KEG_THUNDERBREW, NPC_BREWFEST_KEG_GORDOK, NPC_BREWFEST_KEG_DROHN, NPC_BREWFEST_KEG_TCHALI };
static std::list<uint32> const BrewfestBarkers = { NPC_BREWFEST_BARKER_THUNDERBREW, NPC_BREWFEST_BARKER_GORDOK, NPC_BREWFEST_BARKER_DROHN, NPC_BREWFEST_BARKER_TCHALI };

// 23703 - [DND] Brewfest Dark Iron Event Generator
struct npc_brewfest_dark_iron_generator : public ScriptedAI
{
    npc_brewfest_dark_iron_generator(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;
    bool attack = false;
    uint32 beaten = 0;
    uint32 begunAt = 0;
    ObjectGuid heraldGuid;

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        events.Reset();
        attack = false;
        events.ScheduleEvent(EVENT_BREWFEST_ATTACK_BEGIN, 30 * IN_MILLISECONDS);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void SetData(uint32 type, uint32 /*data*/) override
    {
        if (!attack)
            return;

        if (type == DATA_BREWFEST_DWARF_BEATEN)
            ++beaten;
        else if (type == DATA_BREWFEST_KEGS_EMPTY)
            EndAttack(false);
    }

    void TellAll(std::list<uint32> const& entries, uint32 type, uint32 data)
    {
        for (Creature* creature : me->FindNearestCreatures(entries, BREWFEST_CAMP_RANGE))
            if (creature->IsAIEnabled)
                creature->AI()->SetData(type, data);
    }

    Creature* Herald() { return ObjectAccessor::GetCreature(*me, heraldGuid); }

    Position GetArrivalPoint()
    {
        Position pos = me->GetRandomPoint(*me, BREWFEST_ARRIVAL_RANGE);
        me->UpdateAllowedPositionZ(pos.m_positionX, pos.m_positionY, pos.m_positionZ);
        return pos;
    }

    void PlaceSuperBrew(Position const& pos)
    {
        me->SummonGameObject(GO_BREWFEST_SUPER_BREW_STEIN, pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), pos.GetOrientation(), { }, MINUTE);
    }

    void BeginAttack()
    {
        attack = true;
        beaten = 0;
        begunAt = getMSTime();

        TellAll(BrewfestKegs, DATA_BREWFEST_KEG_ATTACK, 1);
        TellAll(BrewfestBarkers, DATA_BARKER_ATTACK_BEGINS, DATA_BARKER_ATTACK_BEGINS);
        // Every barker puts a super brew on the ground before them
        for (Creature* barker : me->FindNearestCreatures(BrewfestBarkers, BREWFEST_CAMP_RANGE))
            PlaceSuperBrew(barker->GetNearPosition(1.5f, 0.0f));

        if (Creature* herald = me->SummonCreature(NPC_BREWFEST_DARK_IRON_HERALD, *me, TEMPSUMMON_TIMED_DESPAWN, Milliseconds(BREWFEST_ATTACK_TIME + 10 * IN_MILLISECONDS)))
        {
            heraldGuid = herald->GetGUID();
            herald->AI()->Talk(SAY_HERALD_ATTACK);
        }

        events.Reset();
        events.ScheduleEvent(EVENT_BREWFEST_ATTACK_WON, BREWFEST_ATTACK_TIME);
        events.ScheduleEvent(EVENT_BREWFEST_MOLE_MACHINE, urand(1000, 3000));
        events.ScheduleEvent(EVENT_BREWFEST_SUPER_BREW, urand(5000, 10000));
        events.ScheduleEvent(EVENT_BREWFEST_PICK_UP_BREW, 3000);
        events.ScheduleEvent(EVENT_BREWFEST_CHUCK_MUGS, 1000);
        events.ScheduleEvent(EVENT_BREWFEST_SONG, urand(25000, 45000));
    }

    void EndAttack(bool won)
    {
        attack = false;
        events.Reset();
        events.ScheduleEvent(EVENT_BREWFEST_ATTACK_BEGIN, BREWFEST_ATTACK_INTERVAL - std::min(GetMSTimeDiffToNow(begunAt), BREWFEST_ATTACK_TIME));

        TellAll({ NPC_BREWFEST_MOLE_MACHINE_BUNNY, NPC_BREWFEST_DWARF_GUZZLER }, DATA_BREWFEST_LEAVE, 0);
        TellAll(BrewfestKegs, DATA_BREWFEST_KEG_ATTACK, 0);
        TellAll(BrewfestBarkers, DATA_BARKER_ATTACK_ENDS, DATA_BARKER_ATTACK_ENDS);

        std::list<GameObject*> steins;
        me->GetGameObjectListWithEntryInGrid(steins, GO_BREWFEST_SUPER_BREW_STEIN, BREWFEST_CAMP_RANGE);
        for (GameObject* stein : steins)
            stein->Delete();

        std::list<Player*> players;
        me->GetPlayerListInGrid(players, BREWFEST_CAMP_RANGE);
        for (Player* player : players)
            player->SendUpdateWorldState(WORLD_STATE_BREWFEST_DWARVES_BEATEN, beaten);

        if (Creature* herald = Herald())
        {
            herald->AI()->Talk(won ? SAY_HERALD_RETREAT : SAY_HERALD_VICTORY);
            herald->DespawnOrUnsummon(5000);
        }

        if (won)
            DoCast(me, me->GetMapId() == 1 ? SPELL_BREWFEST_PLAYERS_WON_H : SPELL_BREWFEST_PLAYERS_WON_A, true);
    }

    // Everyone who has no sampler left may catch a new one
    void ChuckMugs()
    {
        std::list<Player*> players;
        me->GetPlayerListInGrid(players, BREWFEST_CROWD_RANGE);
        players.remove_if([](Player* player) { return !player->IsAlive() || player->HasItemCount(ITEM_BREWFEST_SAMPLER); });
        if (players.empty())
            return;

        for (Creature* reveler : me->FindNearestCreatures(NPC_BREWFEST_REVELER, BREWFEST_CROWD_RANGE))
        {
            ObjectGuid playerGuid = Trinity::Containers::SelectRandomContainerElement(players)->GetGUID();
            reveler->m_Events.Schedule(urand(0, 2000), [reveler, playerGuid]()
            {
                if (Player* player = ObjectAccessor::GetPlayer(*reveler, playerGuid))
                    if (!player->HasItemCount(ITEM_BREWFEST_SAMPLER))
                        reveler->CastSpell(player, SPELL_BREWFEST_REVELER_CHUCKS_MUG, true);
            });
        }
    }

    void PickUpBrew()
    {
        std::list<GameObject*> steins;
        me->GetGameObjectListWithEntryInGrid(steins, GO_BREWFEST_SUPER_BREW_STEIN, BREWFEST_CAMP_RANGE);
        for (GameObject* stein : steins)
        {
            Player* player = stein->FindNearestPlayer(5.0f);
            if (!player || player->HasAura(SPELL_BREWFEST_DRUNKEN_MASTER))
                continue;

            player->CastSpell(player, SPELL_BREWFEST_DRUNKEN_MASTER, true);
            stein->Delete();
        }
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BREWFEST_ATTACK_BEGIN:
                    // Nobody there to defend the camp: the dwarves wait
                    if (me->FindNearestPlayer(BREWFEST_CROWD_RANGE))
                        BeginAttack();
                    else
                        events.ScheduleEvent(EVENT_BREWFEST_ATTACK_BEGIN, 30 * IN_MILLISECONDS);
                    return;
                case EVENT_BREWFEST_ATTACK_WON:
                    EndAttack(true);
                    return;
                case EVENT_BREWFEST_MOLE_MACHINE:
                    me->SummonCreature(NPC_BREWFEST_MOLE_MACHINE_BUNNY, GetArrivalPoint(), TEMPSUMMON_TIMED_DESPAWN, 20s);
                    events.ScheduleEvent(EVENT_BREWFEST_MOLE_MACHINE, urand(2000, 3000));
                    break;
                case EVENT_BREWFEST_SUPER_BREW:
                    PlaceSuperBrew(GetArrivalPoint());
                    events.ScheduleEvent(EVENT_BREWFEST_SUPER_BREW, urand(30000, 60000));
                    break;
                case EVENT_BREWFEST_PICK_UP_BREW:
                    PickUpBrew();
                    events.ScheduleEvent(EVENT_BREWFEST_PICK_UP_BREW, 500);
                    break;
                case EVENT_BREWFEST_CHUCK_MUGS:
                    ChuckMugs();
                    events.ScheduleEvent(EVENT_BREWFEST_CHUCK_MUGS, 2000);
                    break;
                case EVENT_BREWFEST_SONG:
                    if (Creature* herald = Herald())
                        herald->AI()->Talk(SAY_HERALD_SONG);
                    events.ScheduleEvent(EVENT_BREWFEST_SONG, urand(60000, 90000));
                    break;
            }
        }
    }
};

// 23894 - [DND] Brewfest Dark Iron Spawn Bunny
struct npc_brewfest_dark_iron_mole_machine : public ScriptedAI
{
    npc_brewfest_dark_iron_mole_machine(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;
    ObjectGuid machineGuid;

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        if (GameObject* machine = me->SummonGameObject(GO_BREWFEST_MOLE_MACHINE, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation(), { }, 20, GO_SUMMON_TIMED_DESPAWN))
            machineGuid = machine->GetGUID();

        events.ScheduleEvent(EVENT_BREWFEST_MACHINE_OPENS, 250);
        events.ScheduleEvent(EVENT_BREWFEST_DWARVES_LEAVE_MACHINE, 4000);
        events.ScheduleEvent(EVENT_BREWFEST_MACHINE_GONE, 8000);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void SetData(uint32 type, uint32 /*data*/) override
    {
        if (type == DATA_BREWFEST_LEAVE)
            Leave();
    }

    void Leave()
    {
        events.Reset();
        if (GameObject* machine = ObjectAccessor::GetGameObject(*me, machineGuid))
            machine->Delete();
        machineGuid.Clear();
        me->DespawnOrUnsummon(1);
    }

    void ReleaseDwarves()
    {
        Creature* last = nullptr;
        for (uint32 i = urand(1, 3); i > 0; --i)
            if (Creature* dwarf = me->SummonCreature(NPC_BREWFEST_DWARF_GUZZLER, me->GetNearPosition(2.0f, frand(0.0f, 2 * float(M_PI))), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2s))
                last = dwarf;

        if (last)
            last->AI()->Talk(SAY_GUZZLER_ARRIVE);

        if (!roll_chance_i(35))
            return;

        std::list<Creature*> revelers = me->FindNearestCreatures(NPC_BREWFEST_REVELER, BREWFEST_CROWD_RANGE);
        if (!revelers.empty())
        {
            Creature* reveler = Trinity::Containers::SelectRandomContainerElement(revelers);
            reveler->m_Events.Schedule(urand(500, 2000), [reveler]() { reveler->AI()->Talk(SAY_REVELER_ALARM); });
        }
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        switch (events.ExecuteEvent())
        {
            case EVENT_BREWFEST_MACHINE_OPENS:
                if (GameObject* machine = ObjectAccessor::GetGameObject(*me, machineGuid))
                    machine->UseDoorOrButton();
                break;
            case EVENT_BREWFEST_DWARVES_LEAVE_MACHINE:
                ReleaseDwarves();
                break;
            case EVENT_BREWFEST_MACHINE_GONE:
                Leave();
                break;
        }
    }
};

// 23709 - Dark Iron Guzzler
struct npc_brewfest_dark_iron_guzzler : public ScriptedAI
{
    npc_brewfest_dark_iron_guzzler(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;
    ObjectGuid kegGuid;
    bool beaten = false;

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        // Even if the holiday ends in the middle of an attack, no dwarf stays behind
        me->DespawnOrUnsummon(BREWFEST_ATTACK_TIME + MINUTE * IN_MILLISECONDS);

        events.ScheduleEvent(EVENT_BREWFEST_FIND_KEG, 1000);
        events.ScheduleEvent(EVENT_BREWFEST_SHOVE_PLAYERS, 5000);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void AttackStart(Unit* /*who*/) override { }

    void SetData(uint32 type, uint32 /*data*/) override
    {
        if (type == DATA_BREWFEST_LEAVE && !beaten)
            me->DespawnOrUnsummon(1);
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
    {
        if (beaten || (spell->Id != SPELL_BREWFEST_THROW_MUG && spell->Id != SPELL_BREWFEST_KNOCK_DOWN_POWER_UP))
            return;

        beaten = true;
        events.Reset();
        me->StopMoving();
        if (Creature* generator = me->FindNearestCreature(NPC_BREWFEST_GENERATOR, BREWFEST_CAMP_RANGE))
            generator->AI()->SetData(DATA_BREWFEST_DWARF_BEATEN, 1);
        me->m_Events.Schedule(1, [this]() { me->Kill(me); });
    }

    void MovementInform(uint32 type, uint32 point) override
    {
        if (type != POINT_MOTION_TYPE || point != POINT_BREWFEST_KEG || beaten)
            return;

        if (Creature* keg = ObjectAccessor::GetCreature(*me, kegGuid))
            me->SetFacingToObject(keg);
        events.ScheduleEvent(EVENT_BREWFEST_DRINK, 10000);
    }

    void FindKeg()
    {
        Creature* nearest = nullptr;
        for (Creature* keg : me->FindNearestCreatures(BrewfestKegs, BREWFEST_CAMP_RANGE))
            if (keg->IsAlive() && keg->AI()->GetData(DATA_BREWFEST_KEG_DRAINED) < BREWFEST_KEG_SIPS)
                if (!nearest || me->GetExactDist(keg) < me->GetExactDist(nearest))
                    nearest = keg;

        if (!nearest)
        {
            if (Creature* generator = me->FindNearestCreature(NPC_BREWFEST_GENERATOR, BREWFEST_CAMP_RANGE))
                generator->AI()->SetData(DATA_BREWFEST_KEGS_EMPTY, 1);
            return;
        }

        kegGuid = nearest->GetGUID();
        me->SetWalk(false);
        me->GetMotionMaster()->MovePoint(POINT_BREWFEST_KEG, nearest->GetNearPosition(2.5f, frand(0.0f, 2 * float(M_PI))));
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BREWFEST_FIND_KEG:
                    FindKeg();
                    return;
                case EVENT_BREWFEST_DRINK:
                {
                    Creature* keg = ObjectAccessor::GetCreature(*me, kegGuid);
                    if (!keg || keg->AI()->GetData(DATA_BREWFEST_KEG_DRAINED) >= BREWFEST_KEG_SIPS)
                    {
                        events.ScheduleEvent(EVENT_BREWFEST_FIND_KEG, 500);
                        break;
                    }
                    me->HandleEmoteCommand(EMOTE_ONESHOT_EAT);
                    keg->AI()->SetData(DATA_BREWFEST_KEG_DRAINED, 1);
                    events.ScheduleEvent(EVENT_BREWFEST_DRINK, 20000);
                    break;
                }
                case EVENT_BREWFEST_SHOVE_PLAYERS:
                {
                    std::list<Player*> players;
                    me->GetPlayerListInGrid(players, 5.0f);
                    for (Player* player : players)
                        if (player->IsAlive() && !player->IsGameMaster())
                            player->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), 10.0f, 5.0f);
                    events.ScheduleEvent(EVENT_BREWFEST_SHOVE_PLAYERS, 5000);
                    break;
                }
            }
        }
    }
};

// 23700, 23702, 23706, 24372, 24373 - Festive kegs
struct npc_brewfest_festive_keg : public ScriptedAI
{
    npc_brewfest_festive_keg(Creature* creature) : ScriptedAI(creature) { }

    uint32 sips = 0;

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void AttackStart(Unit* /*who*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_BREWFEST_KEG_DRAINED ? sips : 0;
    }

    void SetData(uint32 type, uint32 data) override
    {
        switch (type)
        {
            case DATA_BREWFEST_KEG_ATTACK:
                sips = 0;
                if (data)
                    DoCast(me, SPELL_BREWFEST_KEG_MARKER, true);
                else
                    me->RemoveAurasDueToSpell(SPELL_BREWFEST_KEG_MARKER);
                break;
            case DATA_BREWFEST_KEG_DRAINED:
                sips += data;
                if (sips >= BREWFEST_KEG_SIPS)
                    me->RemoveAurasDueToSpell(SPELL_BREWFEST_KEG_MARKER);
                break;
        }
    }
};

// 42436 - Drink!
class spell_brewfest_drink : public SpellScript
{
    PrepareSpellScript(spell_brewfest_drink);

    // The empty mug flies at the nearest dwarf in front of the player, or at the S.T.O.U.T. where players practise
    void ThrowMug()
    {
        Player* player = GetCaster()->ToPlayer();
        if (!player)
            return;

        Creature* target = nullptr;
        for (Creature* dwarf : player->FindNearestCreatures(NPC_BREWFEST_DWARF_GUZZLER, 20.0f))
            if (dwarf->IsAlive() && player->HasInArc(float(M_PI), dwarf) && (!target || player->GetExactDist(dwarf) < player->GetExactDist(target)))
                target = dwarf;

        if (target)
        {
            player->CastSpell(target, SPELL_BREWFEST_THROW_MUG, true);
            return;
        }

        Creature* stout = player->FindNearestCreature(NPC_BREWFEST_STOUT, 20.0f);
        if (stout && player->HasInArc(float(M_PI), stout))
        {
            player->CastSpell(stout, SPELL_BREWFEST_THROW_MUG, true);
            player->CastSpell(player, SPELL_BREWFEST_STOUT_CREDIT, true);
        }
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_brewfest_drink::ThrowMug);
    }
};

void AddSC_event_brewfest()
{
    RegisterCreatureAI(npc_brewfest_dark_iron_generator);
    RegisterCreatureAI(npc_brewfest_dark_iron_mole_machine);
    RegisterCreatureAI(npc_brewfest_dark_iron_guzzler);
    RegisterCreatureAI(npc_brewfest_festive_keg);
    new spell_script<spell_brewfest_drink>("spell_brewfest_drink");

    new aura_script<spell_brewfest_giddyup>("spell_brewfest_giddyup");
    new aura_script<spell_brewfest_ram>("spell_brewfest_ram");
    new aura_script<spell_brewfest_ram_fatigue>("spell_brewfest_ram_fatigue");
    new aura_script<spell_brewfest_apple_trap>("spell_brewfest_apple_trap");
    new spell_script<spell_brewfest_throw_keg_player>("spell_brewfest_throw_keg_player");
    new spell_script<spell_brewfest_botm_weak_alcohol>("spell_brewfest_botm_weak_alcohol");
    new spell_script<spell_brewfest_botm_empty_bottle_throw_resolve>("spell_brewfest_botm_empty_bottle_throw_resolve");
    new aura_script<spell_brewfest_botm_bloated>("spell_brewfest_botm_bloated");
    new aura_script<spell_brewfest_botm_internal_combustion>("spell_brewfest_botm_internal_combustion");
    new spell_script<spell_brewfest_botm_teach_language>("spell_brewfest_botm_teach_language");
    new aura_script<spell_brewfest_botm_the_beast_within>("spell_brewfest_botm_the_beast_within");
    new aura_script<spell_brewfest_botm_gassy>("spell_brewfest_botm_gassy");
    new spell_script<spell_brewfest_botm_jungle_madness>("spell_brewfest_botm_jungle_madness");

    new at_brewfest_bark();

    new event_brewfest_month("event_brewfest_botm_january",   { MAIL_TEMPLATE_BOTM_JANUARY_1,   MAIL_TEMPLATE_BOTM_JANUARY_2   }, { QUEST_BREWFEST_BOTM_JANUARY_FIRST,   QUEST_BREWFEST_BOTM_JANUARY_SEASONAL   });
    new event_brewfest_month("event_brewfest_botm_february",  { MAIL_TEMPLATE_BOTM_FEBRUARY_1,  MAIL_TEMPLATE_BOTM_FEBRUARY_2  }, { QUEST_BREWFEST_BOTM_FEBRUARY_FIRST,  QUEST_BREWFEST_BOTM_FEBRUARY_SEASONAL  });
    new event_brewfest_month("event_brewfest_botm_march",     { MAIL_TEMPLATE_BOTM_MARCH_1,     MAIL_TEMPLATE_BOTM_MARCH_2     }, { QUEST_BREWFEST_BOTM_MARCH_FIRST,     QUEST_BREWFEST_BOTM_MARCH_SEASONAL     });
    new event_brewfest_month("event_brewfest_botm_april",     { MAIL_TEMPLATE_BOTM_APRIL_1,     MAIL_TEMPLATE_BOTM_APRIL_2     }, { QUEST_BREWFEST_BOTM_APRIL_FIRST,     QUEST_BREWFEST_BOTM_APRIL_SEASONAL     });
    new event_brewfest_month("event_brewfest_botm_may",       { MAIL_TEMPLATE_BOTM_MAY_1,       MAIL_TEMPLATE_BOTM_MAY_2       }, { QUEST_BREWFEST_BOTM_MAY_FIRST,       QUEST_BREWFEST_BOTM_MAY_SEASONAL       });
    new event_brewfest_month("event_brewfest_botm_june",      { MAIL_TEMPLATE_BOTM_JUNE_1,      MAIL_TEMPLATE_BOTM_JUNE_2      }, { QUEST_BREWFEST_BOTM_JUNE_FIRST,      QUEST_BREWFEST_BOTM_JUNE_SEASONAL      });
    new event_brewfest_month("event_brewfest_botm_july",      { MAIL_TEMPLATE_BOTM_JULY_1,      MAIL_TEMPLATE_BOTM_JULY_2      }, { QUEST_BREWFEST_BOTM_JULY_FIRST,      QUEST_BREWFEST_BOTM_JULY_SEASONAL      });
    new event_brewfest_month("event_brewfest_botm_august",    { MAIL_TEMPLATE_BOTM_AUGUST_1,    MAIL_TEMPLATE_BOTM_AUGUST_2    }, { QUEST_BREWFEST_BOTM_AUGUST_FIRST,    QUEST_BREWFEST_BOTM_AUGUST_SEASONAL    });
    new event_brewfest_month("event_brewfest_botm_september", { MAIL_TEMPLATE_BOTM_SEPTEMBER_1, MAIL_TEMPLATE_BOTM_SEPTEMBER_2 }, { QUEST_BREWFEST_BOTM_SEPTEMBER_FIRST, QUEST_BREWFEST_BOTM_SEPTEMBER_SEASONAL });
    new event_brewfest_month("event_brewfest_botm_october",   { MAIL_TEMPLATE_BOTM_OCTOBER_1,   MAIL_TEMPLATE_BOTM_OCTOBER_2   }, { QUEST_BREWFEST_BOTM_OCTOBER_FIRST,   QUEST_BREWFEST_BOTM_OCTOBER_SEASONAL   });
    new event_brewfest_month("event_brewfest_botm_november",  { MAIL_TEMPLATE_BOTM_NOVEMBER_1,  MAIL_TEMPLATE_BOTM_NOVEMBER_2  }, { QUEST_BREWFEST_BOTM_NOVEMBER_FIRST,  QUEST_BREWFEST_BOTM_NOVEMBER_SEASONAL  });
    new event_brewfest_month("event_brewfest_botm_december",  { MAIL_TEMPLATE_BOTM_DECEMBER_1,  MAIL_TEMPLATE_BOTM_DECEMBER_2  }, { QUEST_BREWFEST_BOTM_DECEMBER_FIRST,  QUEST_BREWFEST_BOTM_DECEMBER_SEASONAL  });
}
