#include "GameCore/Reporting/Status/Functions.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Localization/String.hpp"

namespace GameCore::Reporting::Status {

static bool ms_bEnabled = true;

// Linux XP2 RVA 0x2d4c300
bool Enable(bool state) {
    return std::exchange(ms_bEnabled, state);
}

// Linux XP2 RVA 0x2d4c310
bool IsEnabled() {
    return ms_bEnabled;
}

// Linux XP2 RVA 0x2d4c320
bool IsSuspended() {
    return Context::Globals::IsUnserializing();
}

} // namespace GameCore::Reporting::Status
