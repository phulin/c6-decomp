#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Player {

class HeroDiscoverySourceData {
public:
    // XP2 declaration 0x24245a0
    HeroDiscoverySourceData();
    // XP2 declaration 0x24245c0
    ~HeroDiscoverySourceData();
    HeroDiscoverySourceData(int source, int id = -1);
    bool operator==(const HeroDiscoverySourceData&) const = default;
    GameCore::HeroDiscoverySources eSource;  // 0x0
    int iSourceID;  // 0x4
};

} // namespace GameCore::Player
