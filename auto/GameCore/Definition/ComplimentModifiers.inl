#pragma once
#include "GameCore/Definition/ComplimentModifiers.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::ComplimentModifiers::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::ComplimentModifiers::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::ComplimentModifiers::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void ComplimentModifiers::SetCommemorationType(const char * commemorationType) {
    if (commemorationType) {
        m_CommemorationType = commemorationType;
    } else {
        m_CommemorationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ComplimentModifiers::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ComplimentModifiers::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline ComplimentModifiers::~ComplimentModifiers() = default;
}
