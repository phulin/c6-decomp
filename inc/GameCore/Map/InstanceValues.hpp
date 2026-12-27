#pragma once

#include "Libraries.hpp"

namespace GameCore::Map { class Instance; }

#include "GameCore/Map/Area/Builder.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Continent/ContVector.hpp"
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/FeaturePlots.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Landmass/Builder.hpp"
#include "GameCore/Map/Landmass/Container.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Region/Builder.hpp"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

namespace GameCore::Map {

class InstanceValues {
public:
    GameCore::Map::Player::Visibility::Manager m_kPlayerVisibility;
    GameCore::Map::Terrain::Builder m_kTerrainBuilder;
    GameCore::Map::Improvement::Builder m_kImprovementBuilder;
    GameCore::Map::Improvement::Yields m_kImprovementYields;
    GameCore::Map::Resource::Builder m_kResourceBuilder;
    GameCore::Map::Route::Builder m_kRouteBuilder;
    GameCore::Map::Area::Container m_kAreas;
    GameCore::Map::Area::Builder m_kAreaBuilder;
    GameCore::Map::Landmass::Container m_kLandmasses;
    GameCore::Map::Landmass::Builder m_kLandmassBuilder;
    GameCore::Map::Region::Container m_kRegions;
    GameCore::Map::Region::Builder m_kRegionBuilder;
    GameCore::Map::StartPositioner m_kStartPositioner;
    GameCore::Map::Continent::ContVector m_kContinents;
    GameCore::Map::CityPlots m_kCityPlots;
    GameCore::Map::FeaturePlots m_kFeaturePlots;
    GameCore::Map::CityContainer m_kCities;
    // XP2 declaration 0x2a47330
    InstanceValues(GameCore::Map::Instance * pkParent);
};

} // namespace GameCore::Map
