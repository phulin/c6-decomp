#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_YieldChange.h"
namespace GameCore::Definition {
inline const char * Feature_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Feature_YieldChanges";
}
}
namespace GameCore::Definition {
inline const char * Feature_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, YieldChange, YieldType FROM Feature_YieldChanges ORDER BY rowid";
}
}
