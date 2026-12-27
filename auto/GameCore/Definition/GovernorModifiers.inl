#pragma once
#include "GameCore/Definition/GovernorModifiers.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GovernorModifiers::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernorModifiers::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void GovernorModifiers::SetGovernorType(const char * governorType) {
    if (governorType) {
        m_GovernorType = governorType;
    } else {
        m_GovernorType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorModifiers::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorModifiers::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline GovernorModifiers::~GovernorModifiers() = default;
}
