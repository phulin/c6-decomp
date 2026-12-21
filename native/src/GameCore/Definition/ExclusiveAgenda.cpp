#include "String/BasicT.inl"
#include "GameCore/Definition/ExclusiveAgenda.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Agenda.hpp"

// Linux XP2 RVA 0x2233460
void GameCore::Definition::ExclusiveAgenda::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2292930
int32 GameCore::Definition::ExclusiveAgenda::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ca5e0
void GameCore::Definition::ExclusiveAgenda::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8620
void ExclusiveAgenda::SetAgendaOne(const char * agendaOne) {
    if (agendaOne) {
        m_AgendaOne = agendaOne;
    } else {
        m_AgendaOne.Empty();
    }
}

// Linux XP2 RVA 0x21f8640
void ExclusiveAgenda::SetAgendaTwo(const char * agendaTwo) {
    if (agendaTwo) {
        m_AgendaTwo = agendaTwo;
    } else {
        m_AgendaTwo.Empty();
    }
}

// Linux XP2 RVA 0x2292950
void ExclusiveAgenda::SetAgendaOneReference(const GameCore::Definition::Agenda * agendaOneReference) { m_AgendaOneReference = agendaOneReference; }

// Linux XP2 RVA 0x2292980
void ExclusiveAgenda::SetAgendaTwoReference(const GameCore::Definition::Agenda * agendaTwoReference) { m_AgendaTwoReference = agendaTwoReference; }

// Linux XP2 RVA 0x231bec0
void ExclusiveAgenda::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2233400
ExclusiveAgenda::ExclusiveAgenda() = default;

// Linux XP2 RVA 0x227bbf0
// Linux XP2 RVA 0x227bc20
ExclusiveAgenda::~ExclusiveAgenda() = default;

} // namespace GameCore::Definition
