#pragma once
#include "GameCore/AI/DiplomaticActionHandler.hpp"
#include "GameCore/AI/DiplomaticActionHandler.inl"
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
