#pragma once

#define NOMINMAX
#include <RE/Skyrim.h>

#include <SKSE/SKSE.h>

#include <REX/REX/TOML.h>
#include <cstdint>
#include <styyx-utils.h>

using namespace StyyxUtil;
using namespace std::literals;
namespace logs = SKSE::log;

#if defined(SKYRIM_SUPPORT_AE) || defined(ENABLE_SKYRIM_AE)
#define SKSE_TEMPLATE_SKYRIM_AE 1
#elif defined(SKYRIM_SUPPORT_VR) || defined(ENABLE_SKYRIM_VR)
#define SKSE_TEMPLATE_SKYRIM_VR 1
#else
#define SKSE_TEMPLATE_SKYRIM_SE 1
#endif

#ifdef SKSE_TEMPLATE_SKYRIM_AE
#define REL_ID(se, ae) REL::ID(ae)
#define REL_ID_3(se, ae, vr) REL::ID(ae)
#define OFFSET(se, ae) ae
#define OFFSET_3(se, ae, vr) ae
#elif defined(SKSE_TEMPLATE_SKYRIM_VR)
#define REL_ID(se, ae) REL::ID(se)
#define REL_ID_3(se, ae, vr) REL::ID(vr)
#define OFFSET(se, ae) se
#define OFFSET_3(se, ae, vr) vr
#else
#define REL_ID(se, ae) REL::ID(se)
#define REL_ID_3(se, ae, vr) REL::ID(se)
#define OFFSET(se, ae) se
#define OFFSET_3(se, ae, vr) se
#endif

#define DLLEXPORT __declspec(dllexport)

namespace NOOB
{

inline constexpr auto TOML_D  = "Data/SKSE/Plugins/breaking-bows.toml";
inline constexpr auto TOML_C  = "Data/SKSE/Plugins/breaking-bows_custom.toml";
inline constexpr auto DLLNAME = "breaking-bows";

inline constexpr auto SET_CON = "Settings";

inline constexpr auto SKYRIM            = "Skyrim.esm";
inline constexpr RE::FormID FIREWOOD_ID = 0x6f993;
inline constexpr auto BREAKWORD         = "BowBreakable";
inline constexpr auto BREAKWORD_REQ     = "REQ_BowBreakable";

inline constexpr auto KID_DONE = "KID_KeywordDistributionDone";

namespace DEFAULTS
{
inline constexpr bool DEF_DESTROYBOW              = true;
inline constexpr bool DEF_SPAWNWOOD               = true;
inline constexpr bool DEF_ONLYPOERATTACK          = false;
inline constexpr bool DEF_USEMASS                 = false;
inline constexpr bool DEF_USEHEALTHPERCENT        = false;
inline constexpr bool DEF_PREVENTWITHSKILL        = false;
inline constexpr float DEF_MASSTHRESHOLD          = 2.0f;
inline constexpr float DEF_HEALTHPERCENTTHRESHOLD = 25.0f;
inline constexpr float DEF_WOODCHANCE             = 75.0f;
inline constexpr int32_t DEF_SKILLLEVELTHRESHOLD  = 50;

} // namespace DEFAULTS


} // namespace NOOB