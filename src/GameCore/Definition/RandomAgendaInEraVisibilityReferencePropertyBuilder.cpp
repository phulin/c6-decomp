#include "GameCore/Definition/RandomAgendaInEraVisibilityReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEra.hpp"
#include "GameCore/Definition/Visibility.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229c700
const char * RandomAgendaInEraVisibilityReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Visibilities as T1 "
           "inner join RandomAgendasInEra as T2 on T2.VisibilityType = T1.VisibilityType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229c710
void RandomAgendaInEraVisibilityReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaInEra * row, const GameCore::Definition::Visibility * value) {
    row->SetVisibilityReference(value);
}

} // namespace GameCore::Definition
