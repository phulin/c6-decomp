#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictRequiredFeaturesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
namespace GameCore::Definition {
inline const char * DistrictRequiredFeaturesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join District_RequiredFeatures as T2 on T2.FeatureType = T1.FeatureType "
           "inner join Districts as T3 on T3.DistrictType = T2.DistrictType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DistrictRequiredFeaturesPropertyBuilder::AssignProperty(District * district, FeatureReferenceCollection && requiredFeatures) {
    district->SetRequiredFeatures(std::move(requiredFeatures));
}
}
