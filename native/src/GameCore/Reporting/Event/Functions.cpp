#include "GameCore/Reporting/Event/Functions.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Value.hpp"
#include "Localization/String.hpp"

namespace GameCore::Reporting::Event {

// Linux XP2 RVA 0x2d49190
bool IsSuspended() {
    return Context::Globals::IsUnserializing();
}

} // namespace GameCore::Reporting::Event
