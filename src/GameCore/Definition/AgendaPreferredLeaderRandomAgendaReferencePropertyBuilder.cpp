#include "GameCore/Definition/AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/agenda_preferred_leader.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2282da0
const char* AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomAgendas as T1 "
           "inner join AgendaPreferredLeaders as T2 on T2.AgendaType = T1.AgendaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2282db0
void AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::AssignProperty(
    AgendaPreferredLeader* row, const RandomAgenda* value) {
    row->SetRandomAgendaReference(value);
}

} // namespace GameCore::Definition
