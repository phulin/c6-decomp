#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map {

class InstanceValues {
public:
    // XP2 declaration 0x2a49220
    ~InstanceValues();
private:
    xp2::Type<"GameCore::Map::Player::Visibility::Manager"> m_kPlayerVisibility;  // 0x0
    xp2::Type<"GameCore::Map::Terrain::Builder"> m_kTerrainBuilder;  // 0x58
    xp2::Type<"GameCore::Map::Improvement::Builder"> m_kImprovementBuilder;  // 0x59
    xp2::Type<"GameCore::Map::Improvement::Yields"> m_kImprovementYields;  // 0x5a
    xp2::Type<"GameCore::Map::Resource::Builder"> m_kResourceBuilder;  // 0x5b
    xp2::Type<"GameCore::Map::Route::Builder"> m_kRouteBuilder;  // 0x5c
    xp2::Type<"GameCore::Map::Area::Container"> m_kAreas;  // 0x60
    xp2::Type<"GameCore::Map::Area::Builder"> m_kAreaBuilder;  // 0xb0
    xp2::Type<"GameCore::Map::Landmass::Container"> m_kLandmasses;  // 0xc8
    GameCore::Map::Landmass::Builder m_kLandmassBuilder;  // 0x118
    xp2::Type<"GameCore::Map::Region::Container"> m_kRegions;  // 0x128
    xp2::Type<"GameCore::Map::Region::Builder"> m_kRegionBuilder;  // 0x1c0
    xp2::Type<"GameCore::Map::StartPositioner"> m_kStartPositioner;  // 0x2a8
    GameCore::Map::Continent::ContVector m_kContinents;  // 0x368
    xp2::Type<"GameCore::Map::CityPlots"> m_kCityPlots;  // 0x388
    xp2::Type<"GameCore::Map::FeaturePlots"> m_kFeaturePlots;  // 0x3a0
    xp2::Type<"GameCore::Map::CityContainer"> m_kCities;  // 0x3b0
};

} // namespace xp2::GameCore::Map
