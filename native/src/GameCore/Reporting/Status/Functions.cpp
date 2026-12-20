#include "GameCore/Reporting/Status/Functions.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Localization/String.hpp"

namespace GameCore::Reporting::Status {

// Linux XP2 RVA 0x2d4c320
bool IsSuspended() {
    return Context::Globals::IsUnserializing();
}

} // namespace GameCore::Reporting::Status
