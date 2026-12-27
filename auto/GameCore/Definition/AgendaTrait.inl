#pragma once
#include "GameCore/Definition/AgendaTrait.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::AgendaTrait::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AgendaTrait::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void AgendaTrait::SetAgendaType(const char * agendaType) {
    if (agendaType) {
        m_AgendaType = agendaType;
    } else {
        m_AgendaType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void AgendaTrait::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void AgendaTrait::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline AgendaTrait::~AgendaTrait() = default;
}
