#include "AutoVariable/ToString.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/AI/StateVector.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/AI/StateVector.cpp.h"



namespace GameCore::AI {







// Linux XP2 RVA 0x20966a0
void StateVector::Initialize(int numPlayers) {
    m_states.resize(numPlayers);
}

// Linux XP2 RVA 0x20966b0
void StateVector::Execute(const uint32 nThreadID) {
    for (auto& state : m_states) {
        if (!state.IsValid() || state.m_opponent == static_cast<GameCore::PlayerTypes>(-1)) continue;
        for (auto& transition : state.m_transitions) transition.EvaluateTransition();
    }
    m_isUpdated = true;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2096650
StateVector::StateVector() : m_isUpdated(false) {}

// Linux XP2 RVA 0x20953b0
AutoVariableString StateVector::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text << m_states;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2095360
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::StateVector & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
