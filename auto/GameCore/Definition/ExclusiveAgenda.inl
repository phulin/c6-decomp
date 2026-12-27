#pragma once
#include "GameCore/Definition/ExclusiveAgenda.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::ExclusiveAgenda::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::ExclusiveAgenda::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::ExclusiveAgenda::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void ExclusiveAgenda::SetAgendaOne(const char * agendaOne) {
    if (agendaOne) {
        m_AgendaOne = agendaOne;
    } else {
        m_AgendaOne.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ExclusiveAgenda::SetAgendaTwo(const char * agendaTwo) {
    if (agendaTwo) {
        m_AgendaTwo = agendaTwo;
    } else {
        m_AgendaTwo.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ExclusiveAgenda::SetAgendaOneReference(const GameCore::Definition::Agenda * agendaOneReference) { m_AgendaOneReference = agendaOneReference; }
}
namespace GameCore::Definition {
inline void ExclusiveAgenda::SetAgendaTwoReference(const GameCore::Definition::Agenda * agendaTwoReference) { m_AgendaTwoReference = agendaTwoReference; }
}
namespace GameCore::Definition {
inline void ExclusiveAgenda::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline ExclusiveAgenda::~ExclusiveAgenda() = default;
}
