#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"

// Linux XP2 RVA 0x2bab300
inline int GameCore::Unit::CombatModifiers::GetWMDFalloutResistance() const { return m_iWMDFalloutResistance; }

// Linux XP2 RVA 0x2bab310
inline int GameCore::Unit::CombatModifiers::GetWaterDamageResistance() const { return m_iWaterDamageResistance; }
