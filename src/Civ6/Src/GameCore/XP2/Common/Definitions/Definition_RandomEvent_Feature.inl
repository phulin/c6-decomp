#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Feature.h"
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
