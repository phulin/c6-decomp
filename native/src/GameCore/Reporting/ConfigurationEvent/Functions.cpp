#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"

namespace GameCore::Reporting::ConfigurationEvent {

namespace {
bool enabled = true;
}

// Linux XP2 RVA 0x2d48f70
bool Enable(bool state) {
    return std::exchange(enabled, state);
}

// Linux XP2 RVA 0x2d48f80
bool IsEnabled() {
    return enabled;
}

// Linux XP2 RVA 0x2d48f90
bool IsSuspended() { return false; }

} // namespace GameCore::Reporting::ConfigurationEvent
