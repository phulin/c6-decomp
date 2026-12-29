#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e3280
inline uint32 WMD::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2b9cdd0
inline int32 WMD::GetMaintenance() const {
    return m_Maintenance;
}

} // namespace GameCore::Definition
