#include "GameCore/Definition/Improvement_ValidFeatureFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/improvement_valid_feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298d90
const char* Improvement_ValidFeatureFeatureReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Improvement_ValidFeatures as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298dd0
void Improvement_ValidFeatureFeatureReferencePropertyBuilder::AssignProperty(
    Improvement_ValidFeature* row, const Feature* value) {
    row->SetFeatureReference(value);
}

} // namespace GameCore::Definition
