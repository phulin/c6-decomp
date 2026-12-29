#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
namespace GameCore::AI {
inline void DiplomaticState::InitializeSignals(GameCore::AI::Diplomatic *) {}
}
