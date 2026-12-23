#pragma once

#include "GameCore/Definition/WMD.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e3280
inline uint32 WMD::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
