#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.inl"
inline bool GameCore::AI::HomelandUnit::MarkComplete() const {
    return m_markComplete;
}
namespace GameCore::AI {
inline HomelandUnit::HomelandUnit()
    : m_id(0), m_movesToTarget(0), m_markComplete(true), m_order(static_cast<UnitOperationTypes>(-1)) {}
}
namespace GameCore::AI {
inline const GameCore::Unit::Operations::Request & HomelandUnit::GetUnitOrder() const { return m_order; }
}
namespace GameCore::AI {
inline const GameCore::Unit::Commands::Request & HomelandUnit::GetUnitCommand() const { return m_command; }
}
