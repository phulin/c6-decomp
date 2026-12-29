#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiOperationType.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x206ddd0
inline int32 AiOperationType::GetValue() const {
    return m_Value;
}

} // namespace GameCore::Definition
