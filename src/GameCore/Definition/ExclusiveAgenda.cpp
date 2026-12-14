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
