#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::GreatPersonEarnedBoost
namespace GameCore::Player {
struct GreatPersonEarnedBoost {
public:
    // XP2 declaration 0x2b14a90
    AutoVariableString toString() const;
    GameCore::GreatPersonClassTypes m_eGreatPersonClass;  // offset 0x0
    bool m_bTechBoost;  // offset 0x4
    bool m_bOtherPlayers;  // offset 0x5
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType
namespace GameCore::Player {
struct YieldChangePerEarnedGreatPersonClassOnResourceType {
public:
    // XP2 declaration 0x2b14a30
    AutoVariableString toString() const;
    GameCore::YieldTypes m_eYield;  // offset 0x0
    GameCore::GreatPersonClassTypes m_eGreatPersonClass;  // offset 0x4
    GameCore::ResourceTypes m_eResource;  // offset 0x8
    int m_iAmount;  // offset 0xc
    // XP2 declaration 0x2b14890
    YieldChangePerEarnedGreatPersonClassOnResourceType();
};
}
#endif // XP2 scaffold
