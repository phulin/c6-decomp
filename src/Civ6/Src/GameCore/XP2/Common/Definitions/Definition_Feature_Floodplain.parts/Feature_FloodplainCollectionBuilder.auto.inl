#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Floodplain.h"
namespace GameCore::Definition {
inline const char * Feature_FloodplainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Feature_Floodplains";
}
}
namespace GameCore::Definition {
inline const char * Feature_FloodplainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType FROM Feature_Floodplains ORDER BY rowid";
}
}
