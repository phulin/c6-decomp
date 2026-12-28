#pragma once
#include "GameCore/AI/DiplomaticState.hpp"
#include "GameCore/AI/DiplomaticState.inl"
#include "GameCore/Definition/DiplomaticState.hpp"
inline bool GameCore::AI::DiplomaticState::IsValid() const {
    return m_isActive;
}
inline void GameCore::AI::DiplomaticState::Activate(bool active) {
    this->m_isActive = active;
}
inline bool GameCore::AI::DiplomaticState::HasChangedState() const {
    return m_hasChangedState;
}
inline int GameCore::AI::DiplomaticState::GetStateIndex() const {
    return m_stateIndex;
}
namespace GameCore::AI {
inline GameCore::PlayerTypes DiplomaticState::GetOpponent() const { return m_opponent; }
}
namespace GameCore::AI {
inline const char * DiplomaticState::GetStateName() const {
    return m_stateName.c_str();
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DiplomaticState::GetDiplomaticBonus() const {
    return m_diplomaticBonus;
}
}
namespace GameCore::AI {
inline const GameCore::AI::ActionList & DiplomaticState::GetResponseActions() const {
    return m_responseActions;
}
}
#include "GameCore/AI/Diplomatic.hpp"
namespace GameCore::AI {
inline void DiplomaticState::InitializeSignals(GameCore::AI::Diplomatic *) {}
}
