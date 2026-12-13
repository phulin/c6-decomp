#pragma once

#if 0 // XP2 scaffold
// GameCore::District::Reflection::Constants1
namespace GameCore::District::Reflection {
struct Constants1 {
public:
    // XP2 declaration 0x2726770
    Constants1();
    // XP2 declaration 0x2726b60
    Constants1(GameCore::District::Reflection::Constants1 &&);
    // XP2 declaration 0x27274f0
    Constants1(const GameCore::District::Reflection::Constants1 &);
    uint m_id;  // offset 0x0
    GameCore::PlotCoord m_kLocation;  // offset 0x4
    GameCore::DistrictTypes m_eDistrictType;  // offset 0xc
    bool m_bIsCityCenter;  // offset 0x10
    // No separate body
    bool operator==(const GameCore::District::Reflection::Constants1 &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::District::Reflection::Variants1
namespace GameCore::District::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x2726780
    Variants1();
    // XP2 declaration 0x27267c0
    ~Variants1();
    // XP2 declaration 0x2726ba0
    Variants1(GameCore::District::Reflection::Variants1 &&);
    // XP2 declaration 0x2727530
    Variants1(const GameCore::District::Reflection::Variants1 &);
    // XP2 declaration 0x2728720
    GameCore::District::Reflection::Variants1 & operator=(const GameCore::District::Reflection::Variants1 &);
    GameCore::PlayerTypes m_eOwner;  // offset 0x0
    GameCore::IDType m_iCityID;  // offset 0x4
    int m_iGarrisonDamage;  // offset 0x8
    int m_iOuterDefensesDamage;  // offset 0xc
    int m_iRemainingAttacks;  // offset 0x10
    int m_iExtraRegionalRange;  // offset 0x14
    int m_iExtraRegionalEntertainment;  // offset 0x18
    bool m_bIsComplete;  // offset 0x1c
    bool m_bIsPillaged;  // offset 0x1d
    bool m_bUnderSiege;  // offset 0x1e
    int m_iAirSlots;  // offset 0x20
    GameCore::District::Reflection::ComponentIDArray m_aChildUnits;  // offset 0x28
    // No separate body
    bool operator==(const GameCore::District::Reflection::Variants1 &) const;
};
}
#endif // XP2 scaffold
