#pragma once

#include "GameCore/Definition/Improvement_Adjacency.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5df0
inline const GameCore::Definition::Adjacency_YieldChange * Improvement_Adjacency::GetYieldChangeReference() const {
    return m_YieldChangeReference;
}

} // namespace GameCore::Definition
