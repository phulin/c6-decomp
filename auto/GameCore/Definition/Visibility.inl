#pragma once
#include "GameCore/Definition/Visibility.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Visibility::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Visibility::SetIsRevealAgendas(bool revealAgendas) {
    this->m_RevealAgendas = revealAgendas;
}
inline int32 GameCore::Definition::Visibility::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Visibility::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Visibility::GetTypeHash() const {
    return m_VisibilityTypeHash;
}
inline uint32 GameCore::Definition::Visibility::GetCollectionIndex() const {
    return m_CollectionIndex;
}
namespace GameCore::Definition {
inline void Visibility::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Visibility::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Visibility::~Visibility() = default;
}
