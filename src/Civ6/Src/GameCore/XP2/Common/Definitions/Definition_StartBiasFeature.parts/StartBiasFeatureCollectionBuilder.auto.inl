#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasFeature.h"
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
