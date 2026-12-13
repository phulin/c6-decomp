#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::HeroDiscoverySourceData
namespace GameCore::Player {
struct HeroDiscoverySourceData {
public:
    // XP2 declaration 0x24245a0
    HeroDiscoverySourceData();
    // XP2 declaration 0x24245c0
    ~HeroDiscoverySourceData();
    GameCore::HeroDiscoverySources eSource;  // offset 0x0
    int iSourceID;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::HeroDiscoveryWeightData
namespace GameCore::Player {
class HeroDiscoveryWeightData {
public:
    // XP2 declaration 0x269df00
    AutoVariableString toString() const;
    GameCore::HeroClassTypes m_eHeroClass;  // offset 0x0
    int m_iWeight;  // offset 0x4
};
}
#endif // XP2 scaffold
