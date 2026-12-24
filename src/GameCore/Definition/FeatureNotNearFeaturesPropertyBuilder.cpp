#include <utility>
#include "GameCore/Definition/FeatureNotNearFeaturesPropertyBuilder.hpp"
#include "GameCore/Definition/Feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2293170
const char * FeatureNotNearFeaturesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Feature_NotNearFeatures as T2 on T2.FeatureTypeAvoid = T1.FeatureType "
           "inner join Features as T3 on T3.FeatureType = T2.FeatureType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2293180
void FeatureNotNearFeaturesPropertyBuilder::AssignProperty(Feature * feature, FeatureReferenceCollection && notNearFeatures) {
    feature->SetNotNearFeatures(std::move(notNearFeatures));
}

} // namespace GameCore::Definition
