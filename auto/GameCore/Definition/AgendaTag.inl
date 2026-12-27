#pragma once
#include "GameCore/Definition/AgendaTag.hpp"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
inline void AgendaTag::SetAgendaTagType(const char * agendaTagType) {
    if (agendaTagType) {
        m_AgendaTagType = agendaTagType;
        m_AgendaTagTypeHash = GameCore::Utilities::MakeHash(agendaTagType);
    } else {
        m_AgendaTagType.Empty();
        m_AgendaTagTypeHash = 0;
    }
}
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
