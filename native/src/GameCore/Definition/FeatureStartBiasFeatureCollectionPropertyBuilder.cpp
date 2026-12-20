#include <utility>
#include "GameCore/Definition/FeatureStartBiasFeatureCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/StartBiasFeature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22931d0
const char * FeatureStartBiasFeatureCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasFeatures as T1 "
           "inner join Features as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22931e0
void FeatureStartBiasFeatureCollectionPropertyBuilder::AssignProperty(Feature * feature, StartBiasFeatureReferenceCollection && startBiasFeatureCollection) {
    feature->SetStartBiasFeatureCollection(std::move(startBiasFeatureCollection));
}

} // namespace GameCore::Definition
