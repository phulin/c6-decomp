#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::PlayerCulture::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x27cb620
    Variants1();
    // XP2 declaration 0x27cb700
    GameCore::PlayerCulture::Reflection::Variants1 & operator=(const GameCore::PlayerCulture::Reflection::Variants1 &);
private:
    GameCore::FixedPoint m_xLifetimeCulture;  // 0x0
    int m_iStaycationers;  // 0x4
    int m_iTouristsTo;  // 0x8
    int m_iCurrentGovernment;  // 0xc
    bool m_bAnarchy;  // 0x10
    int m_iNumPolicySlots;  // 0x14
    int m_iNumPolicySlotsOpen;  // 0x18
    int m_iNumPoliciesUnlocked;  // 0x1c
    GameCore::CivicTypes m_iProgressingCivic;  // 0x20
    int m_iTurnsLeft;  // 0x24
    int m_iExtraTradeRouteTourismModifier;  // 0x28
};

} // namespace xp2::GameCore::PlayerCulture::Reflection
