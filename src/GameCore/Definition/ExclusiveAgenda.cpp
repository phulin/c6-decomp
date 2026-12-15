#include "GameCore/Definition/ExclusiveAgenda.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8620
void ExclusiveAgenda::SetAgendaOne(const char* agendaOne) {
    m_AgendaOne = agendaOne ? agendaOne : "";
}

// Linux XP2 RVA 0x21f8640
void ExclusiveAgenda::SetAgendaTwo(const char* agendaTwo) {
    m_AgendaTwo = agendaTwo ? agendaTwo : "";
}

// Linux XP2 RVA 0x2233400
ExclusiveAgenda::ExclusiveAgenda() = default;

// Linux XP2 RVA 0x227bbf0
// Linux XP2 RVA 0x227bc20
ExclusiveAgenda::~ExclusiveAgenda() = default;

// Linux XP2 RVA 0x231bec0
void ExclusiveAgenda::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2292930
    [[nodiscard]] std::int32_t ExclusiveAgenda::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2233460
    void ExclusiveAgenda::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ca5e0
    void ExclusiveAgenda::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2292950
    void ExclusiveAgenda::SetAgendaOneReference(const Agenda* agendaOneReference) { m_AgendaOneReference = agendaOneReference; }

    // Linux XP2 RVA 0x2292980
    void ExclusiveAgenda::SetAgendaTwoReference(const Agenda* agendaTwoReference) { m_AgendaTwoReference = agendaTwoReference; }

    [[nodiscard]] const Agenda* ExclusiveAgenda::agenda_one_reference() const { return m_AgendaOneReference; }

    [[nodiscard]] const Agenda* ExclusiveAgenda::agenda_two_reference() const { return m_AgendaTwoReference; }

}
