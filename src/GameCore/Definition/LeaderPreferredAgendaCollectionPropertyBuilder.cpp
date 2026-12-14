#include "GameCore/Definition/LeaderPreferredAgendaCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Leader.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2299400
const char* LeaderPreferredAgendaCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from AgendaPreferredLeaders as T1 "
           "inner join Leaders as T2 on T2.LeaderType = T1.LeaderType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2299490
void LeaderPreferredAgendaCollectionPropertyBuilder::AssignProperty(
    Leader* row, AgendaPreferredLeaderReferenceCollection&& value) {
    row->SetPreferredAgendaCollection(std::move(value));
}

} // namespace GameCore::Definition
