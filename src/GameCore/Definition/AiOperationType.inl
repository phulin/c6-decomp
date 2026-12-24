#pragma once

#include "GameCore/Definition/AiOperationType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x206ddd0
inline int32 AiOperationType::GetValue() const {
    return m_Value;
}

} // namespace GameCore::Definition
