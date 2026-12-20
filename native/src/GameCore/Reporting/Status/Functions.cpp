#include "GameCore/Reporting/Status/Functions.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Localization/String.hpp"

namespace GameCore::Reporting::Status {

namespace {
bool enabled = true;
}

// Linux XP2 RVA 0x2d4c300
bool Enable(bool state) {
    return std::exchange(enabled, state);
}

// Linux XP2 RVA 0x2d4c310
bool IsEnabled() {
    return enabled;
}

// Linux XP2 RVA 0x2d4c320
bool IsSuspended() {
    return Context::Globals::IsUnserializing();
}

} // namespace GameCore::Reporting::Status
