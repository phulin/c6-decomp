#include "GameCore/Definition/RandomAgendaForCivicVisibilityReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivic.hpp"
#include "GameCore/Definition/Visibility.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229c5e0
const char * RandomAgendaForCivicVisibilityReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Visibilities as T1 "
           "inner join RandomAgendasForCivic as T2 on T2.VisibilityType = T1.VisibilityType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229c640
void RandomAgendaForCivicVisibilityReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaForCivic * row, const GameCore::Definition::Visibility * value) {
    row->SetVisibilityReference(value);
}

} // namespace GameCore::Definition
