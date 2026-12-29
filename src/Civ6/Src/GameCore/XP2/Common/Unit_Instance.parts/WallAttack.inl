#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2167880
inline bool CombatModifiers::IsBypassWalls() const { return m_bBypassWalls; }

// Linux XP2 RVA 0x2167890
inline bool CombatModifiers::IsEnableWallAttack() const { return m_bEnableWallAttack; }

} // namespace GameCore::Unit
