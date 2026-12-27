#pragma once
#include "GameCore/Definition/RandomAgendaCivicTag.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::RandomAgendaCivicTag::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomAgendaCivicTag::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void RandomAgendaCivicTag::SetAgendaTag(const char * agendaTag) {
    if (agendaTag) {
        m_AgendaTag = agendaTag;
    } else {
        m_AgendaTag.Empty();
    }
}
}
namespace GameCore::Definition {
inline void RandomAgendaCivicTag::SetCivicType(const char * civicType) {
    if (civicType) {
        m_CivicType = civicType;
    } else {
        m_CivicType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void RandomAgendaCivicTag::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline RandomAgendaCivicTag::~RandomAgendaCivicTag() = default;
}
