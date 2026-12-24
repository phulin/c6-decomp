#pragma once

#include "GameCore/Unit/CombatModifiers.hpp"

// Linux XP2 RVA 0x28e0810
inline bool GameCore::Unit::CombatModifiers::CanForceRetreat() const { return m_bCanForceRetreat; }
