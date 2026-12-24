#pragma once

#include "GameCore/Unit/Espionage.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x206dfe0
inline UnitOperationTypes Espionage::GetOperation() const {
    return m_eOperation;
}

} // namespace GameCore::Unit
