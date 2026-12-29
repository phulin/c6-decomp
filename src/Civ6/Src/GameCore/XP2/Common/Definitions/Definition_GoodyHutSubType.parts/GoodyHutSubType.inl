#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2b07a70
inline int32 GoodyHutSubType::GetWeight() const {
    return m_Weight;
}

} // namespace GameCore::Definition
