#pragma once
#include "GameCore/Definition/RandomAgendaEraTag.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::RandomAgendaEraTag::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomAgendaEraTag::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void RandomAgendaEraTag::SetAgendaTag(const char * agendaTag) {
    if (agendaTag) {
        m_AgendaTag = agendaTag;
    } else {
        m_AgendaTag.Empty();
    }
}
}
namespace GameCore::Definition {
inline void RandomAgendaEraTag::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
    } else {
        m_EraType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void RandomAgendaEraTag::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline RandomAgendaEraTag::~RandomAgendaEraTag() = default;
}
