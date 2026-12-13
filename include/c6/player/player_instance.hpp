#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::AdditionalPillaging
namespace GameCore::Player {
struct AdditionalPillaging {
public:
    // XP2 declaration 0x2b35af0
    AutoVariableString toString() const;
    GameCore::PlunderTypes m_ePlunderType;  // offset 0x0
    GameCore::ImprovementTypes m_eImprovementType;  // offset 0x4
    GameCore::DistrictTypes m_eDistrictType;  // offset 0x8
    int m_iAmount;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::ChopFeatureBehavior
namespace GameCore::Player {
struct ChopFeatureBehavior {
public:
    // XP2 declaration 0x2b35a90
    AutoVariableString toString() const;
    GameCore::FeatureTypes m_eFeatureType;  // offset 0x0
    bool m_bBan;  // offset 0x4
    GameCore::YieldTypes m_eYield;  // offset 0x8
    int m_iAmount;  // offset 0xc
};
}
#endif // XP2 scaffold
