#pragma once

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"

namespace GameEffects::Modifiers {

// Linux XP2 RVA 0x241bd40
inline FAutoArchive& DynamicModifier::GetAutoArchive() { return m_syncArchive; }

} // namespace GameEffects::Modifiers
