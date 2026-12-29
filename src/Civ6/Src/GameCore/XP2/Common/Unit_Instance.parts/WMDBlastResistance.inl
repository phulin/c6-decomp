#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

// Linux XP2 RVA 0x28e0ed0
inline int GameCore::Unit::CombatModifiers::GetWMDBlastResistance() const { return m_iWMDBlastResistance; }
