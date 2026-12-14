#include "GameCore/Definition/AgendaPreferredLeaderLeaderReferencePropertyBuilder.hpp"
#include "GameCore/Definition/agenda_preferred_leader.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2282ce0
const char* AgendaPreferredLeaderLeaderReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Leaders as T1 "
           "inner join AgendaPreferredLeaders as T2 on T2.LeaderType = T1.LeaderType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2282d70
void AgendaPreferredLeaderLeaderReferencePropertyBuilder::AssignProperty(
    AgendaPreferredLeader* row, const Leader* value) {
    row->SetLeaderReference(value);
}

} // namespace GameCore::Definition
