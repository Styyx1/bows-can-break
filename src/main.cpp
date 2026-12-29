#include "pch.h"

#include "API/FUCK_API.h"
#include "RE/A/ActorEquipManager.h"
#include "RE/A/ActorValueInfo.h"
#include "RE/B/BGSKeyword.h"
#include "RE/B/BSTEvent.h"
#include "RE/F/FormTypes.h"
#include "RE/I/ItemRemoveReason.h"
#include "RE/S/ScriptEventSourceHolder.h"
#include "RE/T/TESDataHandler.h"
#include "RE/T/TESHitEvent.h"
#include "RE/T/TESObjectWEAP.h"
#include "REX/REX/Singleton.h"
#include "REX/REX/TOML.h"
#include "SKSE/API.h"
#include "SKSE/Events.h"
#include "SKSE/Interfaces.h"
#include "SKSE/Logger.h"
#include "imgui.h"
#include "st-actor.h"
#include "st-fui.h"
#include "st-misc.h"
#include "st-random.h"


namespace NOOB
{

using RES        = RE::BSEventNotifyControl;
auto EventResult = RE::BSEventNotifyControl::kContinue;

namespace CONF
{
inline REX::TOML::Bool destroy_bow{SET_CON, "bDestroyBow", DEFAULTS::DEF_DESTROYBOW};
inline REX::TOML::Bool spawn_wood{SET_CON, "bSpawnWood", DEFAULTS::DEF_SPAWNWOOD};
inline REX::TOML::Bool only_power_attacks{SET_CON, "bOnlyUsePowerAttacks", DEFAULTS::DEF_ONLYPOERATTACK};
inline REX::TOML::Bool use_actor_mass{SET_CON, "bUseActorMass", DEFAULTS::DEF_USEMASS};
inline REX::TOML::Bool use_health_percent{SET_CON, "bUseHealthPercentage", DEFAULTS::DEF_USEHEALTHPERCENT};
inline REX::TOML::Bool prevent_with_skill{SET_CON, "bPreventWithSkill", DEFAULTS::DEF_PREVENTWITHSKILL};

inline REX::TOML::F32 mass_threshold{SET_CON, "fMassThreshold", DEFAULTS::DEF_MASSTHRESHOLD};
inline REX::TOML::F32 health_percent_threshold{SET_CON, "fHealthPercentThreshold",
                                               DEFAULTS::DEF_HEALTHPERCENTTHRESHOLD};
inline REX::TOML::F32 wood_chance{SET_CON, "fWoodSpawnChance", DEFAULTS::DEF_WOODCHANCE};
inline REX::TOML::I32 skill_level_threshold{SET_CON, "iSkillLevelThreshold", DEFAULTS::DEF_SKILLLEVELTHRESHOLD};

void UpdateSettings(const bool a_save = false);

} // namespace CONF

void CONF::UpdateSettings(const bool a_save)
{
    auto t = REX::Singleton<REX::TOML::SettingStore>::GetSingleton();
    t->Init(TOML_D, TOML_C);
    if (a_save)
    {
        t->Save();
        return;
    }
    t->Load();
}

namespace FORMS
{
inline RE::TESObjectMISC* g_firewood{nullptr};

void LoadForms();

} // namespace FORMS
void FORMS::LoadForms()
{
    auto dh    = RE::TESDataHandler::GetSingleton();
    g_firewood = dh->LookupForm<RE::TESObjectMISC>(FIREWOOD_ID, SKYRIM);
}

struct BowMenu : FUCK::ITool
{

    const char* Name() const override { return "$BCB_MODNAME"_T; }
    const char* PluginName() const override { return DLLNAME; }
    const char* Group() const override { return "Gameplay"; }
    void OnOpen() override;
    void OnClose() override;
    void Draw() override;

  private:
    void LoadSettings();
    void ResetSettings();
    void DrawBools();
    void DrawSliders();
    void DrawSystem();
    bool _destroyBow{true};
    bool _spawnWood{true};
    bool _onlyPower{true};
    bool _useMass{true};
    bool _useHealth{false};
    bool _useSkill{false};
    float _massThreshold{2.0f};
    float _healthPercent{25.0f};
    float _woodChance{75.0f};
    int32_t _skillThreshold{50};
};
void BowMenu::OnOpen()
{
    LoadSettings();
}
void BowMenu::OnClose()
{
    CONF::UpdateSettings(true);
}
void BowMenu::Draw()
{
    if (FUCK::CollapsingHeader("$BCB_SETTINGS"_T, ImGuiTreeNodeFlags_DefaultOpen))
    {
        DrawBools();
        DrawSliders();
    }
    if (FUCK::CollapsingHeader("$BCB_SYSTEM"_T, ImGuiTreeNodeFlags_DefaultOpen))
    {
        DrawSystem();
    }
}
void BowMenu::LoadSettings()
{
    _destroyBow     = CONF::destroy_bow.GetValue();
    _spawnWood      = CONF::spawn_wood.GetValue();
    _onlyPower      = CONF::only_power_attacks.GetValue();
    _useMass        = CONF::use_actor_mass.GetValue();
    _useHealth      = CONF::use_health_percent.GetValue();
    _useSkill       = CONF::prevent_with_skill.GetValue();
    _massThreshold  = CONF::mass_threshold.GetValue();
    _healthPercent  = CONF::health_percent_threshold.GetValue();
    _woodChance     = CONF::wood_chance.GetValue();
    _skillThreshold = CONF::skill_level_threshold.GetValue();
}
void BowMenu::ResetSettings()
{
    using namespace DEFAULTS;
    _destroyBow     = DEF_DESTROYBOW;
    _spawnWood      = DEF_SPAWNWOOD;
    _onlyPower      = DEF_ONLYPOERATTACK;
    _useMass        = DEF_USEMASS;
    _useHealth      = DEF_USEHEALTHPERCENT;
    _useSkill       = DEF_PREVENTWITHSKILL;
    _massThreshold  = DEF_MASSTHRESHOLD;
    _healthPercent  = DEF_HEALTHPERCENTTHRESHOLD;
    _woodChance     = DEF_WOODCHANCE;
    _skillThreshold = DEF_SKILLLEVELTHRESHOLD;

    CONF::destroy_bow.SetValue(_destroyBow);
    CONF::spawn_wood.SetValue(_spawnWood);
    CONF::only_power_attacks.SetValue(_onlyPower);
    CONF::use_actor_mass.SetValue(_useMass);
    CONF::use_health_percent.SetValue(_useHealth);
    CONF::prevent_with_skill.SetValue(_useSkill);
    CONF::mass_threshold.SetValue(_massThreshold);
    CONF::health_percent_threshold.SetValue(_healthPercent);
    CONF::wood_chance.SetValue(_woodChance);
    CONF::skill_level_threshold.SetValue(_skillThreshold);

    CONF::UpdateSettings(true);
}
void BowMenu::DrawBools()
{

    FUCKUtil::Checkbox("$BCB_DESTROYBOW"_T, _destroyBow, CONF::destroy_bow, "$BCB_TOOLDESTROYBOW"_T);
    FUCKUtil::Checkbox("$BCB_SPAWNWOOD"_T, _spawnWood, CONF::spawn_wood, "$BCB_TOOLSPAWNWOOD"_T);
    FUCKUtil::Checkbox("$BCB_ONLYPOWER"_T, _onlyPower, CONF::only_power_attacks, "$BCB_TOOLONLYPOWER"_T);
    FUCKUtil::Checkbox("$BCB_USEMASS"_T, _useMass, CONF::use_actor_mass, "$BCB_TOOLUSEMASS"_T);
    FUCKUtil::Checkbox("$BCB_USEHEALTHPERC"_T, _useHealth, CONF::use_health_percent, "$BCB_TOOLUSEHEALTH"_T);
    FUCKUtil::Checkbox("$BCB_USESKILL"_T, _useSkill, CONF::prevent_with_skill, "$BCB_TOOLUSESKILL"_T);
}
void BowMenu::DrawSliders()
{
    FUCKUtil::SliderFloat("$BCB_MASSTHRESHOLD"_T, _massThreshold, CONF::mass_threshold, 0.5f, 3.0f,
                          "$BCB_TOOLMASSTHRESHOLD"_T);
    FUCKUtil::SliderFloat("$BCB_HEALTHPERCENT"_T, _healthPercent, CONF::health_percent_threshold, 1.0f, 100.0f,
                          "$BCB_TOOLHEALTHPERCENT"_T, "%.2f%%");
    FUCKUtil::SliderFloat("$BCB_WOODCHANCE"_T, _woodChance, CONF::wood_chance, 0.0f, 100.0f, "$BCB_TOOLWOODCHANCE"_T,
                          "%.2f%%");
    FUCKUtil::SliderInt<int32_t>("$BCB_SKILLLEVEL"_T, _skillThreshold, CONF::skill_level_threshold, int32_t(0),
                                 int32_t(100), "$BCB_TOOLSKILLLEVEL"_T);
}
void BowMenu::DrawSystem()
{
    if (FUCK::Button("$BCB_RESET"_T))
    {
        ResetSettings();
    }
}

void RegisterMenu();
inline BowMenu g_bowMenu;

namespace EVN
{

void RegisterEvents();

struct HitEvn : REX::Singleton<HitEvn>, RE::BSTEventSink<RE::TESHitEvent>
{
    void Register();

  private:
    bool IsInMassRange(RE::Actor* a_attacker) const;
    bool UseOrIsPowerAttack(RE::Actor* a_attacker) const;
    bool CanDefenderWeaponBreak(RE::Actor* a_victim, RE::TESObjectWEAP* a_weapon) const;
    bool IsDefenderProtected(RE::Actor* a_victim) const;
    bool IsInHealthRange(RE::Actor* a_victim) const;
    bool IsHighSkill(RE::Actor* a_victim) const;
    void ProcessWeaponLoss(RE::Actor* a_victim, RE::TESObjectWEAP* a_weapon);

  protected:
    RES ProcessEvent(const RE::TESHitEvent* a_event, RE::BSTEventSource<RE::TESHitEvent>*) override;
};
void HitEvn::Register()
{
    if (const auto src = RE::ScriptEventSourceHolder::GetSingleton(); src)
    {
        src->AddEventSink(this);
        logs::info("Registered for HitEvent");
    }
}
bool HitEvn::IsInMassRange(RE::Actor* a_attacker) const
{
    if (!a_attacker)
    {
        return true;
    }

    if (CONF::use_actor_mass.GetValue())
    {
        return a_attacker->GetActorValue(RE::ActorValue::kMass) >= CONF::mass_threshold.GetValue();
    }
    return true;
}
bool HitEvn::UseOrIsPowerAttack(RE::Actor* a_attacker) const
{
    if (!a_attacker)
    {
        return true;
    }
    if (CONF::only_power_attacks.GetValue())
    {
        return ActorUtil::IsPowerAttacking(a_attacker);
    }
    return true;
}
bool HitEvn::CanDefenderWeaponBreak(RE::Actor* a_victim, RE::TESObjectWEAP* a_weapon) const
{

    bool breakable = a_weapon->HasKeywordString(BREAKWORD) || a_weapon->HasKeywordString(BREAKWORD_REQ);

    if (!breakable)
    {
        return false;
    }

    auto state = a_victim->GetAttackState();

    bool bowState = false;

    switch (state)
    {

        case RE::ATTACK_STATE_ENUM::kBowNextAttack:
        case RE::ATTACK_STATE_ENUM::kBowAttached:
        case RE::ATTACK_STATE_ENUM::kBowDraw:
        case RE::ATTACK_STATE_ENUM::kBowDrawn:
        case RE::ATTACK_STATE_ENUM::kBowFollowThrough:
        case RE::ATTACK_STATE_ENUM::kBowReleased:
        case RE::ATTACK_STATE_ENUM::kBowReleasing:
            bowState = true;
            break;
        default:
            break;
    }
    return bowState;
}
bool HitEvn::IsDefenderProtected(RE::Actor* a_victim) const
{
    if (!a_victim)
    {
        return false;
    }
    return a_victim->HasEffectWithKeywordActive("UnbreakableBow");
}
bool HitEvn::IsInHealthRange(RE::Actor* a_victim) const
{
    if (!a_victim)
    {
        return true;
    }
    if (CONF::use_health_percent.GetValue())
    {
        return ActorUtil::GetActorValuePercentage(a_victim, RE::ActorValue::kHealth) <=
               CONF::health_percent_threshold.GetValue() / 100.0f;
    }
    return true;
}
bool HitEvn::IsHighSkill(RE::Actor* a_victim) const
{

    if (!a_victim)
    {
        return false;
    }
    if (CONF::prevent_with_skill.GetValue())
    {
        return a_victim->GetBaseActorValue(RE::ActorValue::kArchery) >= CONF::skill_level_threshold.GetValue();
    }
    return false;
}
void HitEvn::ProcessWeaponLoss(RE::Actor* a_victim, RE::TESObjectWEAP* a_weapon)
{

    if (!a_victim || !a_weapon)
    {
        return;
    }

    RE::ActorEquipManager* em = RE::ActorEquipManager::GetSingleton();
    if (CONF::destroy_bow.GetValue())
    {
        em->UnequipObject(a_victim, a_weapon, nullptr, 1, nullptr, false, true, true, true);
        a_victim->RemoveItem(a_weapon, 1, RE::ITEM_REMOVE_REASON::kRemove, nullptr, nullptr, nullptr);
        if (CONF::spawn_wood.GetValue())
        {
            if (RandomiserUtil::IsPercentageChanceFloat(CONF::wood_chance.GetValue()))
            {
                a_victim->PlaceObjectAtMe(FORMS::g_firewood, false);
            }
        }
    }
    else
    {
        em->UnequipObject(a_victim, a_weapon, nullptr, 1, nullptr, false, true, true, true);
        a_victim->DropObject(a_weapon, nullptr, 1);
    }
}
RES HitEvn::ProcessEvent(const RE::TESHitEvent* a_event, RE::BSTEventSource<RE::TESHitEvent>*)
{
    using hit = RE::TESHitEvent::Flag;
    if (!a_event || !a_event->target || !a_event->cause || !a_event->source || a_event->projectile)
    {
        return EventResult;
    }

    RE::Actor* archer = a_event->target ? a_event->target->As<RE::Actor>() : nullptr;

    if (!archer || !archer->currentProcess || !archer->GetHighProcess() || !archer->Get3D())
    {
        return EventResult;
    }

    RE::Actor* attacker = a_event->cause ? a_event->cause->As<RE::Actor>() : nullptr;

    if (!attacker || !attacker->currentProcess || !attacker->GetHighProcess() || !attacker->Get3D())
    {
        return EventResult;
    }

    if (!IsInMassRange(attacker) || !UseOrIsPowerAttack(attacker) || IsDefenderProtected(archer) ||
        !IsInHealthRange(archer) || IsHighSkill(archer))
    {
        return EventResult;
    }

    RE::TESObjectWEAP* attacker_weap = attacker->GetWieldingWeapon();

    if (!attacker_weap || !attacker_weap->IsMelee() || attacker_weap->IsHandToHandMelee())
    {
        return EventResult;
    }

    RE::TESObjectWEAP* archer_weap = ActorUtil::GetWieldingWeapon(archer);

    if (!archer_weap || !(archer_weap->IsBow() || archer_weap->IsCrossbow()) || archer_weap->IsBound())
    {

        return EventResult;
    }

    if (CanDefenderWeaponBreak(archer, archer_weap))
    {
        ProcessWeaponLoss(archer, archer_weap);
    }
    return EventResult;
}


} // namespace EVN
void EVN::RegisterEvents()
{
    HitEvn::GetSingleton()->Register();
}

} // namespace NOOB

void NOOB::RegisterMenu()
{
    if (FUCK::Connect(DLLNAME))
    {
        FUCK::RegisterTool(&g_bowMenu);
    }
}

void Listener(SKSE::MessagingInterface::Message* a_msg)
{
    switch (a_msg->type)
    {
        case SKSE::MessagingInterface::kDataLoaded:
            NOOB::FORMS::LoadForms();
            NOOB::RegisterMenu();
            NOOB::EVN::RegisterEvents();
            break;
        default:
            break;
    }
}

SKSEPluginLoad(const SKSE::LoadInterface* skse)
{
    Init(skse);

    NOOB::CONF::UpdateSettings();
    if (!SKSE::GetMessagingInterface()->RegisterListener(Listener))
    {
        return false;
    }

    return true;
}