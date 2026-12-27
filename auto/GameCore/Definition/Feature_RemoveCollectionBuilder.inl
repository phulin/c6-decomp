#pragma once
#include "GameCore/Definition/Feature_RemoveCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Feature_RemoveCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Feature_Removes";
}
}
namespace GameCore::Definition {
inline const char * Feature_RemoveCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, Yield, YieldType FROM Feature_Removes ORDER BY rowid";
}
}
