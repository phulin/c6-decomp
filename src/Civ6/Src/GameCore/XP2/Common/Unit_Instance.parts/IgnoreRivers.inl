#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

// Linux XP2 RVA 0x293ea20
inline bool GameCore::Unit::MovementModifiers::CanIgnoreRivers() const { return m_bIgnoreRivers; }
