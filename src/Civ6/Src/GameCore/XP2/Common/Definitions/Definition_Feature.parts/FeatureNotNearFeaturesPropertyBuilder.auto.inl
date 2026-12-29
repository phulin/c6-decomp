#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureNotNearFeaturesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
namespace GameCore::Definition {
inline const char * FeatureNotNearFeaturesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Feature_NotNearFeatures as T2 on T2.FeatureTypeAvoid = T1.FeatureType "
           "inner join Features as T3 on T3.FeatureType = T2.FeatureType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void FeatureNotNearFeaturesPropertyBuilder::AssignProperty(Feature * feature, FeatureReferenceCollection && notNearFeatures) {
    feature->SetNotNearFeatures(std::move(notNearFeatures));
}
}
