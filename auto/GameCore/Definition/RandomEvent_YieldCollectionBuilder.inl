#pragma once
#include "GameCore/Definition/RandomEvent_YieldCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * RandomEvent_YieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Yields";
}
}
namespace GameCore::Definition {
inline const char * RandomEvent_YieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Amount, FeatureType, Percentage, RandomEventType, ReplaceFeature, Turn, YieldType FROM"
           " RandomEvent_Yields ORDER BY rowid";
}
}
