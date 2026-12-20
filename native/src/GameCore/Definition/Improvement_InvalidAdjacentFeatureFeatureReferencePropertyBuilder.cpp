#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298b10
const char * Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Improvement_InvalidAdjacentFeatures as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298b40
void Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_InvalidAdjacentFeature * row, const GameCore::Definition::Feature * value) {
    row->SetFeatureReference(value);
}

} // namespace GameCore::Definition
