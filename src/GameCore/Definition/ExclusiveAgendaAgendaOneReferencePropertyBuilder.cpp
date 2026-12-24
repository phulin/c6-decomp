#include "GameCore/Definition/ExclusiveAgendaAgendaOneReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/ExclusiveAgenda.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2292900
const char * ExclusiveAgendaAgendaOneReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join ExclusiveAgendas as T2 on T2.AgendaOne = T1.AgendaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2292940
void ExclusiveAgendaAgendaOneReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExclusiveAgenda * row, const GameCore::Definition::Agenda * value) {
    row->SetAgendaOneReference(value);
}

} // namespace GameCore::Definition
