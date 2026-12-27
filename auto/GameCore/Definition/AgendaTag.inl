#pragma once
#include "GameCore/Definition/AgendaTag.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::AgendaTag::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::AgendaTag::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::AgendaTag::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::AgendaTag::GetTypeHash() const {
    return m_AgendaTagTypeHash;
}
namespace GameCore::Definition {
inline void AgendaTag::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline AgendaTag::~AgendaTag() = default;
}
namespace GameCore::Definition {
inline void AgendaTag::SetRandomAgendaCollection(AgendaReferenceCollection && randomAgendaCollection) {
    m_RandomAgendaCollection = std::move(randomAgendaCollection);
}
}
