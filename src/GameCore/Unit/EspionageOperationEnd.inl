#pragma once

#include "GameCore/Unit/Espionage.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x27048f0
inline int Espionage::GetOperationEndTurn() const {
    return m_iOperationEndTurn;
}

} // namespace GameCore::Unit
