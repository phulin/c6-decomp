#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/PlotYieldData.hpp"

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2d01490
void Instance::Uninitialize() { Reset(); }

} // namespace GameCore::Map::Area

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2d01350
Instance::Instance() = default;

// Linux XP2 RVA 0x2d01420
Instance::~Instance() = default;

} // namespace GameCore::Map::Area
