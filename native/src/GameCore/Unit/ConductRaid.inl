#pragma once

#include "GameCore/Unit/CombatModifiers.hpp"

// Linux XP2 RVA 0x21435d0
inline bool GameCore::Unit::CombatModifiers::CanConductRaid() const { return m_bConductRaid; }
