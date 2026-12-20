#include <utility>
#include "GameCore/Definition/BuildingValidFeaturesPropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2286640
const char * BuildingValidFeaturesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Building_ValidFeatures as T2 on T2.FeatureType = T1.FeatureType "
           "inner join Buildings as T3 on T3.BuildingType = T2.BuildingType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2286650
void BuildingValidFeaturesPropertyBuilder::AssignProperty(Building * building, FeatureReferenceCollection && validFeatures) {
    building->SetValidFeatures(std::move(validFeatures));
}

} // namespace GameCore::Definition
