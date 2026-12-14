#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects::Effects {

class TooltippedTrackedValue {
public:
    // XP2 declaration 0x243d760
    ~TooltippedTrackedValue();
    // XP2 declaration 0x25fdfd0
    TooltippedTrackedValue();
private:
    int m_Amount;  // 0x0
    int m_Divisor;  // 0x4
    xp2::Type<"TrackedValue::TrackedValuePriority"> m_Priority;  // 0x8
    xp2::Type<"TrackedValue::TrackedValueId"> m_StringHash;  // 0xc
    xp2::Type<"std::__1::string"> m_String;  // 0x10
};

} // namespace xp2::GameEffects::Effects
