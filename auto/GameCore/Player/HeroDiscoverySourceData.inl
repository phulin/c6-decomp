#pragma once
#include "GameCore/Player/HeroDiscoverySourceData.hpp"
namespace GameCore::Player {
inline HeroDiscoverySourceData::HeroDiscoverySourceData()
    : eSource(HeroDiscoverySources(0)), iSourceID(-1) {
}
}
namespace GameCore::Player {
inline HeroDiscoverySourceData::~HeroDiscoverySourceData() = default;
}
