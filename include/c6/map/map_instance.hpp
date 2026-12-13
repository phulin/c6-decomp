#pragma once

#if 0 // XP2 scaffold
// GameCore::Map::InstanceValues
namespace GameCore::Map {
class InstanceValues {
public:
    // XP2 declaration 0x2a49220
    ~InstanceValues();
    // XP2 declaration 0x2a47330  stock constructor
    InstanceValues(GameCore::Map::Instance * pkParent);
    GameCore::Map::Player::Visibility::Manager m_kPlayerVisibility;  // offset 0x0
    GameCore::Map::Terrain::Builder m_kTerrainBuilder;  // offset 0x58
    GameCore::Map::Improvement::Builder m_kImprovementBuilder;  // offset 0x59
    GameCore::Map::Improvement::Yields m_kImprovementYields;  // offset 0x5a
    GameCore::Map::Resource::Builder m_kResourceBuilder;  // offset 0x5b
    GameCore::Map::Route::Builder m_kRouteBuilder;  // offset 0x5c
    GameCore::Map::Area::Container m_kAreas;  // offset 0x60
    GameCore::Map::Area::Builder m_kAreaBuilder;  // offset 0xb0
    GameCore::Map::Landmass::Container m_kLandmasses;  // offset 0xc8
    GameCore::Map::Landmass::Builder m_kLandmassBuilder;  // offset 0x118
    GameCore::Map::Region::Container m_kRegions;  // offset 0x128
    GameCore::Map::Region::Builder m_kRegionBuilder;  // offset 0x1c0
    GameCore::Map::StartPositioner m_kStartPositioner;  // offset 0x2a8
    GameCore::Map::Continent::ContVector m_kContinents;  // offset 0x368
    GameCore::Map::CityPlots m_kCityPlots;  // offset 0x388
    GameCore::Map::FeaturePlots m_kFeaturePlots;  // offset 0x3a0
    GameCore::Map::CityContainer m_kCities;  // offset 0x3b0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x2a474e0
// DWARF Map_Instance.cpp:149; GameCore::Map::Get()
const GameCore::Map::Instance & GameCore::Map::Get();
// XP2 declaration 0x2a47570
// DWARF Map_Instance.cpp:193; GameCore::Map::EditInstance()
GameCore::Map::Instance & GameCore::Map::EditInstance();
// XP2 declaration 0x2a47580
// DWARF Map_Instance.cpp:201; GameCore::Map::Edit()
GameCore::Map::Instance & GameCore::Map::Edit();
#endif // XP2 scaffold: outside stock declarations
