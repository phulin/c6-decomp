#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameEffects::Effects {

class TooltippedTrackedValue {
    int m_Amount;
    int m_Divisor;
    TrackedValue::TrackedValuePriority m_Priority;
    TrackedValue::TrackedValueId m_StringHash;
    std::string m_String;
public:
    // XP2 declaration 0x25fdfd0
    TooltippedTrackedValue();
    // XP2 declaration 0x2371690
    bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2371890
    void UpdateTrackedValue(TrackedValue & changingValue, GameCore::FixedPoint changeAmount);
    // XP2 declaration 0x2371940
    GameCore::FixedPoint GetChangeAmount();
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x25fdfd0
inline TooltippedTrackedValue::TooltippedTrackedValue()
    : m_Amount(0), m_StringHash(0), m_String("") {}

} // namespace GameEffects::Effects
