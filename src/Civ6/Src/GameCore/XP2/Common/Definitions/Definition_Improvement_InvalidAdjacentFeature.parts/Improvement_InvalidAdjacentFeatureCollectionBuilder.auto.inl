#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_InvalidAdjacentFeature.h"
namespace GameCore::Definition {
inline const char * Improvement_InvalidAdjacentFeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_InvalidAdjacentFeatures";
}
}
namespace GameCore::Definition {
inline const char * Improvement_InvalidAdjacentFeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, ImprovementType FROM Improvement_InvalidAdjacentFeatures ORDER BY rowid";
}
}
