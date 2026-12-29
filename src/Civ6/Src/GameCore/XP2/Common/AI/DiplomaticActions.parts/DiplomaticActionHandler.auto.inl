#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
namespace GameCore::AI {
inline GameCore::PlayerTypes DiplomaticActionHandler::GetOpponent() const { return m_opponent; }
}
namespace GameCore::AI {
inline void DiplomaticActionHandler::ClearAction(GameCore::AI::DiplomaticActions action) {
    m_desirability[unsigned(action)] = 0;
    m_cost[unsigned(action)] = 0;
}
}
namespace GameCore::AI {
inline DiplomaticActionHandler::DiplomaticActionHandler()
    : m_isInitialized(false),
      m_evaluators(nullptr),
      m_owner(static_cast<PlayerTypes>(-1)),
      m_opponent(static_cast<PlayerTypes>(-1)),
      m_allianceValue(0),
      m_warValue(0),
      m_warValuePenalties(0) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DiplomaticActionHandler::GetWarValue() const {
    return m_warValue;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DiplomaticActionHandler::GetWarCost() const {
    return m_warValuePenalties;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DiplomaticActionHandler::GetAllianceValue() const {
    return m_allianceValue;
}
}
