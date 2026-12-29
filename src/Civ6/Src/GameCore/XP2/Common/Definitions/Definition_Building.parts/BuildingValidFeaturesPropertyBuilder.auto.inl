#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingValidFeaturesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
namespace GameCore::Definition {
inline const char * BuildingValidFeaturesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Building_ValidFeatures as T2 on T2.FeatureType = T1.FeatureType "
           "inner join Buildings as T3 on T3.BuildingType = T2.BuildingType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BuildingValidFeaturesPropertyBuilder::AssignProperty(Building * building, FeatureReferenceCollection && validFeatures) {
    building->SetValidFeatures(std::move(validFeatures));
}
}
