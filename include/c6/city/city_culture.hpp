#pragma once

#if 0 // XP2 scaffold
// GameCore::City::GreatWorkYieldModifier
namespace GameCore::City {
struct GreatWorkYieldModifier {
public:
    // No separate body
    AutoVariableString toString() const;
    GameCore::GreatWorkObjectTypes m_eGreatWorkObject;  // offset 0x0
    GameCore::YieldTypes m_eYield;  // offset 0x4
    int m_iYieldChange;  // offset 0x8
    int m_iScalingFactor;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::TourismModifier
namespace GameCore::City {
struct TourismModifier {
public:
    // No separate body
    AutoVariableString toString() const;
    GameCore::ImprovementTypes m_eImprovement;  // offset 0x0
    GameCore::GreatWorkObjectTypes m_eGreatWorkObject;  // offset 0x4
    bool m_bAffectsWonder;  // offset 0x8
    bool m_bAffectsReligiousTourism;  // offset 0x9
    int m_iScalingFactor;  // offset 0xc
    int m_iTourismModifierID;  // offset 0x10
};
}
#endif // XP2 scaffold
