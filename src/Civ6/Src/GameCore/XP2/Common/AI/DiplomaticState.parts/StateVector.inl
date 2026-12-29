#pragma once

#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x206d450
inline GameCore::AI::DiplomaticState & StateVector::operator[](int i) {
    return m_states[i];
}

// Linux XP2 RVA 0x206d930
inline const GameCore::AI::DiplomaticState & StateVector::operator[](int i) const {
    return m_states[i];
}

} // namespace GameCore::AI
