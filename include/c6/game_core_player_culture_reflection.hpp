#pragma once

#if 0 // XP2 scaffold
// GameCore::PlayerCulture::Reflection::Variants1
namespace GameCore::PlayerCulture::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x27cb620
    Variants1();
    // XP2 declaration 0x27cb700
    GameCore::PlayerCulture::Reflection::Variants1 & operator=(const GameCore::PlayerCulture::Reflection::Variants1 &);
    GameCore::FixedPoint m_xLifetimeCulture;  // offset 0x0
    int m_iStaycationers;  // offset 0x4
    int m_iTouristsTo;  // offset 0x8
    int m_iCurrentGovernment;  // offset 0xc
    bool m_bAnarchy;  // offset 0x10
    int m_iNumPolicySlots;  // offset 0x14
    int m_iNumPolicySlotsOpen;  // offset 0x18
    int m_iNumPoliciesUnlocked;  // offset 0x1c
    GameCore::CivicTypes m_iProgressingCivic;  // offset 0x20
    int m_iTurnsLeft;  // offset 0x24
    int m_iExtraTradeRouteTourismModifier;  // offset 0x28
    // No separate body
    bool operator==(const GameCore::PlayerCulture::Reflection::Variants1 &) const;
};
}
#endif // XP2 scaffold
