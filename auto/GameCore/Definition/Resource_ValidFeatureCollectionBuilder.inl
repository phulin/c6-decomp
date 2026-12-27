#pragma once
#include "GameCore/Definition/Resource_ValidFeatureCollectionBuilder.hpp"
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
