#include "GameCore/Definition/BuildingRequiredFeaturesPropertyBuilder.hpp"
#include "GameCore/Definition/building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2285c50
const char* BuildingRequiredFeaturesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Building_RequiredFeatures as T2 on T2.FeatureType = T1.FeatureType "
           "inner join Buildings as T3 on T3.BuildingType = T2.BuildingType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2285c90
void BuildingRequiredFeaturesPropertyBuilder::AssignProperty(
    Building* row, FeatureReferenceCollection&& value) {
    row->SetRequiredFeatures(std::move(value));
}

} // namespace GameCore::Definition
