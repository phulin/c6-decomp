#pragma once

#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"

// Linux XP2 RVA 0x289c250
inline void TrackedValue::ShrinkToFit() { m_Steps.shrink_to_fit(); }
