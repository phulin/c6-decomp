#include "GameCore/Map/Area/Builder.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/PlotYieldData.hpp"

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2cebd50
Builder::~Builder() = default;

} // namespace GameCore::Map::Area

namespace GameCore::Map {

// Linux XP2 RVA 0x2cebd40
Area::Builder::Builder(GameCore::Map::Instance * pkParent) : m_pkParent(pkParent), m_pkAreaFinder(nullptr) {}

// Linux XP2 RVA 0x2ceea90
GameCore::Pathfinder::Instance * Area::Builder::GetPathfinder() {
    return m_pkAreaFinder;
}

} // namespace GameCore::Map
