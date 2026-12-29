#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_ValidFeature.h"
namespace GameCore::Definition {
inline const char * Resource_ValidFeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_ValidFeatures";
}
}
namespace GameCore::Definition {
inline const char * Resource_ValidFeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, ResourceType FROM Resource_ValidFeatures ORDER BY rowid";
}
}
