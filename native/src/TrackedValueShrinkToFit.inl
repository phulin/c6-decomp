#pragma once

#include "TrackedValue.inl"

// Linux XP2 RVA 0x289c250
inline void TrackedValue::ShrinkToFit() { m_Steps.shrink_to_fit(); }
