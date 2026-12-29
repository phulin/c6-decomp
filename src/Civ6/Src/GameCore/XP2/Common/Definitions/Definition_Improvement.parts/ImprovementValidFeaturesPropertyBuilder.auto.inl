#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementValidFeaturesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
namespace GameCore::Definition {
inline const char * ImprovementValidFeaturesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Improvement_ValidFeatures as T2 on T2.FeatureType = T1.FeatureType "
           "inner join Improvements as T3 on T3.ImprovementType = T2.ImprovementType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ImprovementValidFeaturesPropertyBuilder::AssignProperty(Improvement * improvement, FeatureReferenceCollection && validFeatures) {
    improvement->SetValidFeatures(std::move(validFeatures));
}
}
