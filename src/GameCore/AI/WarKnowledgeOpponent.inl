#pragma once

#include "GameCore/AI/WarKnowledge.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2003ff0
inline GameCore::PlayerTypes WarKnowledge::Opponent() const { return m_opponent; }

} // namespace GameCore::AI
