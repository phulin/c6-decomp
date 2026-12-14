#include "GameCore/Definition/RandomAgendaAgendaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/random_agenda.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229bea0
const char* RandomAgendaAgendaReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join RandomAgendas as T2 on T2.AgendaType = T1.AgendaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229bed0
void RandomAgendaAgendaReferencePropertyBuilder::AssignProperty(
    RandomAgenda* row, const Agenda* value) {
    row->SetAgendaReference(value);
}

} // namespace GameCore::Definition
