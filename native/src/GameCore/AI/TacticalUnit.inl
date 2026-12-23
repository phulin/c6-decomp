#pragma once

#include "GameCore/AI/TacticalUnit.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x21a36a0
inline int TacticalUnit::GetID() const {
    return m_iID;
}

// Linux XP2 RVA 0x21a3a60
inline int TacticalUnit::GetAuxIntData() const {
    return m_iAuxData;
}

} // namespace GameCore::AI
