#include "GameCore/Definition/ImprovementValidFeaturesPropertyBuilder.hpp"
#include "GameCore/Definition/improvement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298250
const char* ImprovementValidFeaturesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Improvement_ValidFeatures as T2 on T2.FeatureType = T1.FeatureType "
           "inner join Improvements as T3 on T3.ImprovementType = T2.ImprovementType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2298260
void ImprovementValidFeaturesPropertyBuilder::AssignProperty(
    Improvement* row, FeatureReferenceCollection&& value) {
    row->SetValidFeatures(std::move(value));
}

} // namespace GameCore::Definition
