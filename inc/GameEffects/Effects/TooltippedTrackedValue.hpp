#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }

#include "GameCore/FixedPoint.hpp"
#include "TrackedValue.hpp"
#include "uint.hpp"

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
