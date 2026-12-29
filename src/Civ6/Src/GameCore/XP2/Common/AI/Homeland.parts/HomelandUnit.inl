#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x213ca50
inline void HomelandUnit::SetUnitOrder(const GameCore::Unit::Operations::Request & request) { m_order = request; }

// Linux XP2 RVA 0x213cd00
inline void HomelandUnit::SetUnitCommand(const GameCore::Unit::Commands::Request & request) { m_command = request; }

// Linux XP2 RVA 0x213d0f0
inline int HomelandUnit::GetID() const { return static_cast<int>(m_id); }

// Linux XP2 RVA 0x213ca30
inline void HomelandUnit::SetID(uint id) {
    m_id = id;
}

// Linux XP2 RVA 0x213ca40
inline void HomelandUnit::SetMarkComplete(bool mark) {
    m_markComplete = mark;
}

} // namespace GameCore::AI
