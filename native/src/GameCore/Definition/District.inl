#pragma once

#include "GameCore/Definition/District.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5910
inline int32 District::GetMaintenance() const {
    return m_Maintenance;
}

// Linux XP2 RVA 0x1fcccf0
inline uint32 District::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x1fe2500
inline bool District::IsInternalOnly() const {
    return m_InternalOnly;
}

} // namespace GameCore::Definition
