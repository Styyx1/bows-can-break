#include "pch.h"

#include "RE/B/BGSKeyword.h"
#include "RE/F/FormTypes.h"
#include "RE/T/TESDataHandler.h"

namespace NOOB
{

namespace FORMS
{
inline RE::TESObjectMISC* g_firewood{nullptr};
inline RE::BGSKeyword* g_breakableKey{nullptr};
inline RE::BGSKeyword* g_breakableKeyRequiem{nullptr};

void LoadForms();
void LookupKeywords();
} // namespace FORMS
void FORMS::LoadForms()
{
    auto dh    = RE::TESDataHandler::GetSingleton();
    g_firewood = dh->LookupForm<RE::TESObjectMISC>(FIREWOOD_ID, SKYRIM);
}

void FORMS::LookupKeywords()
{
    g_breakableKey = RE::TESForm::LookupByEditorID<RE::BGSKeyword>(BREAKWORD);
    if (!g_breakableKey)
    {
        logs::warn("can not find: {}", BREAKWORD);
    }
    g_breakableKeyRequiem = RE::TESForm::LookupByEditorID<RE::BGSKeyword>(BREAKWORD_REQ);
    if (!g_breakableKeyRequiem)
    {
        logs::warn("can not find: {}", BREAKWORD_REQ);
    }
}

} // namespace NOOB

SKSEPluginLoad(const SKSE::LoadInterface* skse)
{
    Init(skse);
    logs::info("Hello SKSE Template");
    return true;
}