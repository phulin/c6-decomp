#pragma once
#include "GameCore/Definition/RandomEvent_FeatureCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * RandomEvent_FeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Features";
}
}
namespace GameCore::Definition {
inline const char * RandomEvent_FeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, RandomEventType FROM RandomEvent_Features ORDER BY rowid";
}
}
