#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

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

namespace GameCore::PlayerCulture::Reflection {

struct SlotValuePair {
    GameCore::HashID id;
    int index;
    SlotValuePair();
    // XP2 declaration 0x27a1030
    SlotValuePair(GameCore::HashID vid, int vindex);
};

} // namespace GameCore::PlayerCulture::Reflection

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::PlayerCulture::Reflection {

using SlotArray = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::PlayerCulture::Reflection

namespace GameCore::PlayerCulture::Reflection { struct SlotValuePair; }

namespace GameCore::PlayerCulture::Reflection {

using SlotValueArray = ::Types::Vector<GameCore::PlayerCulture::Reflection::SlotValuePair, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::PlayerCulture::Reflection
