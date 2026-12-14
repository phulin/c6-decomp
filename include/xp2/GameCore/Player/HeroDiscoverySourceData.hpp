#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class HeroDiscoverySourceData {
public:
    // XP2 declaration 0x24245a0
    HeroDiscoverySourceData();
    // XP2 declaration 0x24245c0
    ~HeroDiscoverySourceData();
private:
    GameCore::HeroDiscoverySources eSource;  // 0x0
    int iSourceID;  // 0x4
};

} // namespace xp2::GameCore::Player
