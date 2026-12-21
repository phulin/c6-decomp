#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"

namespace GameCore::Reporting::ConfigurationEvent {

static bool ms_bEnabled = true;

// Linux XP2 RVA 0x2d48f70
bool Enable(bool state) {
    return std::exchange(ms_bEnabled, state);
}

// Linux XP2 RVA 0x2d48f80
bool IsEnabled() {
    return ms_bEnabled;
}

// Linux XP2 RVA 0x2d48f90
bool IsSuspended() { return false; }

} // namespace GameCore::Reporting::ConfigurationEvent
