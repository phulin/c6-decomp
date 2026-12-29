#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Area_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Landmass_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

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
