#pragma once

#include "GameCore/Definition/Building_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a1270
inline const Resource * Building_XP2::GetResourceTypeConvertedToPowerReference() const {
    return m_ResourceTypeConvertedToPowerReference;
}

} // namespace GameCore::Definition
