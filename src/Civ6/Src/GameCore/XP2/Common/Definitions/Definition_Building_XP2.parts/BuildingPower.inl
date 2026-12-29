#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a1270
inline const Resource * Building_XP2::GetResourceTypeConvertedToPowerReference() const {
    return m_ResourceTypeConvertedToPowerReference;
}

} // namespace GameCore::Definition
