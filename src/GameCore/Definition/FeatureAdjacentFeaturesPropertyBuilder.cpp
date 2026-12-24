#include <utility>
#include "GameCore/Definition/FeatureAdjacentFeaturesPropertyBuilder.hpp"
#include "GameCore/Definition/Feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22929e0
const char * FeatureAdjacentFeaturesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Feature_AdjacentFeatures as T2 on T2.FeatureTypeAdjacent = T1.FeatureType "
           "inner join Features as T3 on T3.FeatureType = T2.FeatureType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22929f0
void FeatureAdjacentFeaturesPropertyBuilder::AssignProperty(Feature * feature, FeatureReferenceCollection && adjacentFeatures) {
    feature->SetAdjacentFeatures(std::move(adjacentFeatures));
}

} // namespace GameCore::Definition
