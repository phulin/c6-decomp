#pragma once

#include "GameCore/AI/HomelandUnit.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x213ca50
inline void HomelandUnit::SetUnitOrder(const GameCore::Unit::Operations::Request & request) { m_order = request; }

} // namespace GameCore::AI
