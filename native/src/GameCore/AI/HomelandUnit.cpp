#include "GameCore/AI/HomelandUnit.hpp"

// Linux XP2 RVA 0x213ca30
void GameCore::AI::HomelandUnit::SetID(uint id) {
    this->m_id = id;
}

// Linux XP2 RVA 0x213ca40
void GameCore::AI::HomelandUnit::SetMarkComplete(bool mark) {
    this->m_markComplete = mark;
}

// Linux XP2 RVA 0x213d110
bool GameCore::AI::HomelandUnit::MarkComplete() const {
    return m_markComplete;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2134b80
HomelandUnit::HomelandUnit()
    : m_id(0), m_movesToTarget(0), m_markComplete(true), m_order(UnitOperationTypes{-1}) {}

// Linux XP2 RVA 0x213ca50
void HomelandUnit::SetUnitOrder(const GameCore::Unit::Operations::Request & request) { m_order = request; }

// Linux XP2 RVA 0x213cd00
void HomelandUnit::SetUnitCommand(const GameCore::Unit::Commands::Request & request) { m_command = request; }

// Linux XP2 RVA 0x213d0f0
int HomelandUnit::GetID() const { return static_cast<int>(m_id); }

// Linux XP2 RVA 0x213d100
const GameCore::Unit::Operations::Request & HomelandUnit::GetUnitOrder() const { return m_order; }

// Linux XP2 RVA 0x213d1b0
const GameCore::Unit::Commands::Request & HomelandUnit::GetUnitCommand() const { return m_command; }

} // namespace GameCore::AI
