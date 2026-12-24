#pragma once

#include "GameCore/Unit/MovementModifiers.hpp"

// Linux XP2 RVA 0x293ea20
inline bool GameCore::Unit::MovementModifiers::CanIgnoreRivers() const { return m_bIgnoreRivers; }
