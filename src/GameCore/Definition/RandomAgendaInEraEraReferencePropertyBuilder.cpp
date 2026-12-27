#include "GameCore/Definition/RandomAgendaInEraEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/RandomAgendaInEra.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229c6d0
const char * RandomAgendaInEraEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join RandomAgendasInEra as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229c6e0
void RandomAgendaInEraEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaInEra * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}

} // namespace GameCore::Definition
