#include "GameCore/Definition/RandomAgendaLeaderCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/random_agenda.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229bef0
const char* RandomAgendaLeaderCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Leaders as T1 "
           "inner join AgendaPreferredLeaders as T2 on T2.LeaderType = T1.LeaderType "
           "inner join RandomAgendas as T3 on T3.AgendaType = T2.AgendaType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229bf30
void RandomAgendaLeaderCollectionPropertyBuilder::AssignProperty(
    RandomAgenda* row, LeaderReferenceCollection&& value) {
    row->SetLeaderCollection(std::move(value));
}

} // namespace GameCore::Definition
