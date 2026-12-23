#include "Types/VectorLifetime.inl"
#include "GameCore/AI/StateVector.hpp"
#include "AutoVariableString.hpp"

// Linux XP2 RVA 0x2082590
void GameCore::AI::StateVector::ResetTurn() {
    this->m_isUpdated = false;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x206c510
GameCore::AI::StateVector::iterator StateVector::begin() {
    return m_states.begin();
}

// Linux XP2 RVA 0x206c520
GameCore::AI::StateVector::iterator StateVector::end() {
    return m_states.end();
}

// Linux XP2 RVA 0x206d4b0
void StateVector::Uninitialize() {
    m_states.clear();
    m_isUpdated = false;
}

// Linux XP2 RVA 0x20966a0
void StateVector::Initialize(int numPlayers) {
    m_states.resize(numPlayers);
}

// Linux XP2 RVA 0x20966b0
void StateVector::Execute(const uint32 nThreadID) {
    for (auto& state : m_states) {
        if (!state.IsValid() || state.m_opponent == GameCore::PlayerTypes{-1}) continue;
        for (auto& transition : state.m_transitions) transition.EvaluateTransition();
    }
    m_isUpdated = true;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x206d450
GameCore::AI::DiplomaticState & StateVector::operator[](int i) {
    return m_states[i];
}

// Linux XP2 RVA 0x206d930
const GameCore::AI::DiplomaticState & StateVector::operator[](int i) const {
    return m_states[i];
}

// Linux XP2 RVA 0x2096650
StateVector::StateVector() : m_isUpdated(false) {}

} // namespace GameCore::AI
