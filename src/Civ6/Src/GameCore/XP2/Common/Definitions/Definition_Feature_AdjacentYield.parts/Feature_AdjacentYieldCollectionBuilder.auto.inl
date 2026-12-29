#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_AdjacentYield.h"
namespace GameCore::Definition {
inline const char * Feature_AdjacentYieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Feature_AdjacentYields";
}
}
namespace GameCore::Definition {
inline const char * Feature_AdjacentYieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, YieldChange, YieldType FROM Feature_AdjacentYields ORDER BY rowid";
}
}
