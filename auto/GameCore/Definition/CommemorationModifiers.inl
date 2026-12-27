#pragma once
#include "GameCore/Definition/CommemorationModifiers.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::CommemorationModifiers::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::CommemorationModifiers::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::CommemorationModifiers::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void CommemorationModifiers::SetCommemorationType(const char * commemorationType) {
    if (commemorationType) {
        m_CommemorationType = commemorationType;
    } else {
        m_CommemorationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CommemorationModifiers::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CommemorationModifiers::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline CommemorationModifiers::~CommemorationModifiers() = default;
}
