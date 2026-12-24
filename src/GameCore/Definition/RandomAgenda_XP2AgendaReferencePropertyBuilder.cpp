#include "GameCore/Definition/RandomAgenda_XP2AgendaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/RandomAgenda_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229c730
const char * RandomAgenda_XP2AgendaReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join RandomAgendas_XP2 as T2 on T2.AgendaType = T1.AgendaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229c770
void RandomAgenda_XP2AgendaReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgenda_XP2 * row, const GameCore::Definition::Agenda * value) {
    row->SetAgendaReference(value);
}

} // namespace GameCore::Definition
