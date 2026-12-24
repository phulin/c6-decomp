#include "GameCore/Definition/AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AgendaPreferredLeader.hpp"
#include "GameCore/Definition/RandomAgenda.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2282da0
const char * AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomAgendas as T1 "
           "inner join AgendaPreferredLeaders as T2 on T2.AgendaType = T1.AgendaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2282db0
void AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::AssignProperty(GameCore::Definition::AgendaPreferredLeader * row, const GameCore::Definition::RandomAgenda * value) {
    row->SetRandomAgendaReference(value);
}

} // namespace GameCore::Definition
