#include "GameCore/Definition/StartingBoostedTechnologyEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/StartingBoostedTechnology.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321150
const char * StartingBoostedTechnologyEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join StartingBoostedTechnologies as T2 on T2.Era = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2321160
void StartingBoostedTechnologyEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedTechnology * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}

} // namespace GameCore::Definition
