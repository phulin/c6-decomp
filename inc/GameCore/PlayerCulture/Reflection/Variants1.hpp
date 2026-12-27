#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/FixedPoint.hpp"

namespace GameCore::PlayerCulture::Reflection {

struct Variants1 {
    GameCore::FixedPoint m_xLifetimeCulture;
    int m_iStaycationers;
    int m_iTouristsTo;
    int m_iCurrentGovernment;
    bool m_bAnarchy;
    int m_iNumPolicySlots;
    int m_iNumPolicySlotsOpen;
    int m_iNumPoliciesUnlocked;
    GameCore::CivicTypes m_iProgressingCivic;
    int m_iTurnsLeft;
    int m_iExtraTradeRouteTourismModifier;
    bool operator==(const GameCore::PlayerCulture::Reflection::Variants1 &) const;
};

} // namespace GameCore::PlayerCulture::Reflection
