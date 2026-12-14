#include "GameCore/Definition/StartingBoostedTechnologyTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/starting_boosted_technology.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321180
const char* StartingBoostedTechnologyTechnologyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join StartingBoostedTechnologies as T2 on T2.Technology = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2321190
void StartingBoostedTechnologyTechnologyReferencePropertyBuilder::AssignProperty(
    StartingBoostedTechnology* row, const Technology* value) {
    row->SetTechnologyReference(value);
}

} // namespace GameCore::Definition
