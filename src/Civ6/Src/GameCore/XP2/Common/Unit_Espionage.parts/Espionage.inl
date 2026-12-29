#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2bea320
inline void Espionage::SetOperationEndTurn(int iNewValue) {
    m_iOperationEndTurn = iNewValue;
}

} // namespace GameCore::Unit
