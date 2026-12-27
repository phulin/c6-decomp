#pragma once

#include "Libraries.hpp"

#include "GameCore/HeroDiscoverySources.hpp"

namespace GameCore::Player {

struct HeroDiscoverySourceData {
    GameCore::HeroDiscoverySources eSource;
    int iSourceID;
    // XP2 declaration 0x24245a0
    HeroDiscoverySourceData();
    // XP2 declaration 0x24245c0
    ~HeroDiscoverySourceData() = default;
};

} // namespace GameCore::Player
