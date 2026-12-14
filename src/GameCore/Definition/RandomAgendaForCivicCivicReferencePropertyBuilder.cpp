#include "GameCore/Definition/RandomAgendaForCivicCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/random_agenda_for_civic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229c5b0
const char* RandomAgendaForCivicCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join RandomAgendasForCivic as T2 on T2.CivicType = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229c5c0
void RandomAgendaForCivicCivicReferencePropertyBuilder::AssignProperty(
    RandomAgendaForCivic* row, const Civic* value) {
    row->SetCivicReference(value);
}

} // namespace GameCore::Definition
