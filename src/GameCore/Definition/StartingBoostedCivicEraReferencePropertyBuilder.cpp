#include "GameCore/Definition/StartingBoostedCivicEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/starting_boosted_civic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321120
const char* StartingBoostedCivicEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join StartingBoostedCivics as T2 on T2.Era = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2321130
void StartingBoostedCivicEraReferencePropertyBuilder::AssignProperty(
    StartingBoostedCivic* row, const Era* value) {
    row->SetEraReference(value);
}

} // namespace GameCore::Definition
