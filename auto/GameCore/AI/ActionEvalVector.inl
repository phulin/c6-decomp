#pragma once
#include "GameCore/AI/ActionEvalVector.hpp"
inline bool GameCore::AI::ActionEvalVector::IsReady() const {
    return m_isUpdated;
}
inline void GameCore::AI::ActionEvalVector::ResetTurn() {
    this->m_isUpdated = false;
}
namespace GameCore::AI {
inline GameCore::AI::ActionEvalVector::iterator ActionEvalVector::begin() {
    return m_actions.begin();
}
}
namespace GameCore::AI {
inline GameCore::AI::ActionEvalVector::iterator ActionEvalVector::end() {
    return m_actions.end();
}
}
namespace GameCore::AI {
inline void ActionEvalVector::Uninitialize() {
    m_actions.clear();
    m_isUpdated = false;
}
}
#include "AutoVariable/ToString.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::AI {
inline AutoVariableString ActionEvalVector::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Updated=%i, Actions=", m_isUpdated);
    text << m_actions;
    return text;
}
}
