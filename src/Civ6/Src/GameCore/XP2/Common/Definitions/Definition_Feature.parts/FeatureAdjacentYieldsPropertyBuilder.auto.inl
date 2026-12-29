#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureAdjacentYieldsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
namespace GameCore::Definition {
inline const char * FeatureAdjacentYieldsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Feature_AdjacentYields as T1 "
           "inner join Features as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void FeatureAdjacentYieldsPropertyBuilder::AssignProperty(Feature * feature, Feature_AdjacentYieldReferenceCollection && adjacentYields) {
    feature->SetAdjacentYields(std::move(adjacentYields));
}
}
