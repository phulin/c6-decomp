#pragma once
#include "GameCore/Definition/Feature_FloodplainCollectionBuilder.hpp"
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
