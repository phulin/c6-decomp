#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::CityResource
namespace GameCore::Player {
class CityResource {
public:
    uint m_cityID;  // offset 0x0
    GameCore::ResourceTypes m_eResource;  // offset 0x4
    // XP2 declaration 0x2b6bd00
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::ResourceSource
namespace GameCore::Player {
struct ResourceSource {
public:
    GameCore::ResourceTypes m_eResource;  // offset 0x0
    int m_iResourceAmount;  // offset 0x4
    uint m_uiPlotIndex;  // offset 0x8
    bool m_bPillaged;  // offset 0xc
    // XP2 declaration 0x2b74a40
    ResourceSource();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::ResourceSourceSummary
namespace GameCore::Player {
struct ResourceSourceSummary {
public:
    GameCore::ResourceTypes m_eResource;  // offset 0x0
    int m_iResourceAmount;  // offset 0x4
    bool m_bAnyPillaged;  // offset 0x8
    // XP2 declaration 0x2b74ac0
    ResourceSourceSummary();
};
}
#endif // XP2 scaffold
