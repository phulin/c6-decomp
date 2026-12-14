#include "GameCore/Definition/StartingBoostedCivicCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/starting_boosted_civic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23210f0
const char* StartingBoostedCivicCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join StartingBoostedCivics as T2 on T2.Civic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2321100
void StartingBoostedCivicCivicReferencePropertyBuilder::AssignProperty(
    StartingBoostedCivic* row, const Civic* value) {
    row->SetCivicReference(value);
}

} // namespace GameCore::Definition
