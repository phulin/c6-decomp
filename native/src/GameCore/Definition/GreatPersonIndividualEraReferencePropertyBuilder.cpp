#include "GameCore/Definition/GreatPersonIndividualEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2296040
const char * GreatPersonIndividualEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join GreatPersonIndividuals as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2296050
void GreatPersonIndividualEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}

} // namespace GameCore::Definition
