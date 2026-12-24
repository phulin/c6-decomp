#pragma once

#include "GameCore/Definition/GoodyHutSubType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2b07a70
inline int32 GoodyHutSubType::GetWeight() const {
    return m_Weight;
}

} // namespace GameCore::Definition
