#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"

// Linux XP2 RVA 0x21435d0
inline bool GameCore::Unit::CombatModifiers::CanConductRaid() const { return m_bConductRaid; }
