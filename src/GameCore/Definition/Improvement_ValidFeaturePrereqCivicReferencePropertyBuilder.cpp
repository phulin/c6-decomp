#include "GameCore/Definition/Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/improvement_valid_feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298df0
const char* Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Improvement_ValidFeatures as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298e00
void Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::AssignProperty(
    Improvement_ValidFeature* row, const Civic* value) {
    row->SetPrereqCivicReference(value);
}

} // namespace GameCore::Definition
