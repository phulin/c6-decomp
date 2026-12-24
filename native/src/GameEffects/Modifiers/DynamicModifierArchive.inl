#pragma once

#include "GameEffects/Modifiers/DynamicModifier.hpp"

namespace GameEffects::Modifiers {

// Linux XP2 RVA 0x241bd40
inline FAutoArchive& DynamicModifier::GetAutoArchive() { return m_syncArchive; }

} // namespace GameEffects::Modifiers
