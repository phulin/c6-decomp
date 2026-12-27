#pragma once
#include "GameCore/Definition/StartBiasFeatureCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * StartBiasFeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartBiasFeatures";
}
}
namespace GameCore::Definition {
inline const char * StartBiasFeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, FeatureType, Tier FROM StartBiasFeatures ORDER BY rowid";
}
}
