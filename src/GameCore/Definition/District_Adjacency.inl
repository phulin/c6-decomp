#pragma once

#include "GameCore/Definition/District_Adjacency.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5820
inline const Adjacency_YieldChange * District_Adjacency::GetYieldChangeReference() const {
    return m_YieldChangeReference;
}

} // namespace GameCore::Definition
