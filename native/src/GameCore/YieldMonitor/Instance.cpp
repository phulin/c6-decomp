#include "GameCore/YieldMonitor/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Trade/Route.hpp"

namespace GameCore::YieldMonitor {

// Linux XP2 RVA 0x2c660d0
void Instance::Initialize() {
    InitializePlotYields();
    InitializeTradeYields();
    RegisterEvents();
}

} // namespace GameCore::YieldMonitor
