#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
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
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::AI {
inline AutoVariableString StateVector::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text << m_states;
    return text;
}
}
