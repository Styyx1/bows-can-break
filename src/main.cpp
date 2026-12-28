#include "pch.h"

#include "RE/B/BGSKeyword.h"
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

void FORMS::LookupKeywords() {}

} // namespace NOOB

SKSEPluginLoad(const SKSE::LoadInterface* skse)
{
    Init(skse);
    logs::info("Hello SKSE Template");
    return true;
}