#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_GovernmentExclusive_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Policy_GovernmentExclusive_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Policy_GovernmentExclusive_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Policy_GovernmentExclusive_XP2::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * Policy_GovernmentExclusive_XP2::GetPolicyType() const { return m_PolicyType.IsValid() ? m_PolicyType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Policy_GovernmentExclusive_XP2::GetGovernmentType() const { return m_GovernmentType.IsValid() ? m_GovernmentType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
}
