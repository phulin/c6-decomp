#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x206dfe0
inline UnitOperationTypes Espionage::GetOperation() const {
    return m_eOperation;
}

} // namespace GameCore::Unit
