#pragma once

#include "Types/VectorLifetime.inl"
#include "GameCore/AI/ActionEvalVector.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x206d980
inline const GameCore::AI::DiplomaticActionHandler & ActionEvalVector::operator[](int i) const {
    return m_actions[i];
}

// Linux XP2 RVA 0x206da00
inline GameCore::AI::DiplomaticActionHandler & ActionEvalVector::operator[](int i) {
    return m_actions[i];
}

} // namespace GameCore::AI
