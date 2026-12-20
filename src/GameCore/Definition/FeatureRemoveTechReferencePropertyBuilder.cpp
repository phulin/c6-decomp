#include "GameCore/Definition/FeatureRemoveTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22931a0
const char* FeatureRemoveTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Features as T2 on T2.RemoveTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22931b0
void FeatureRemoveTechReferencePropertyBuilder::AssignProperty(
    Feature* row, const Technology* value) {
    row->SetRemoveTechReference(value);
}

} // namespace GameCore::Definition
