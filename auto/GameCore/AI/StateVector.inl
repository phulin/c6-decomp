#pragma once
#include "GameCore/AI/StateVector.hpp"
inline void GameCore::AI::StateVector::ResetTurn() {
    this->m_isUpdated = false;
}
namespace GameCore::AI {
inline GameCore::AI::StateVector::iterator StateVector::begin() {
    return m_states.begin();
}
}
namespace GameCore::AI {
inline GameCore::AI::StateVector::iterator StateVector::end() {
    return m_states.end();
}
}
namespace GameCore::AI {
inline void StateVector::Uninitialize() {
    m_states.clear();
    m_isUpdated = false;
}
}
#include "AutoVariable/ToString.inl"
#include "Types/VectorLifetime.inl"
#include "AutoVariableString.hpp"
namespace GameCore::AI {
inline AutoVariableString StateVector::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text << m_states;
    return text;
}
}
