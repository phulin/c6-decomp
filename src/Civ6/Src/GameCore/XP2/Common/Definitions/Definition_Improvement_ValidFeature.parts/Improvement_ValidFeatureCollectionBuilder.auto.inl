#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.h"
namespace GameCore::Definition {
inline const char * Improvement_ValidFeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_ValidFeatures";
}
}
namespace GameCore::Definition {
inline const char * Improvement_ValidFeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, ImprovementType, PrereqCivic, PrereqTech FROM Improvement_ValidFeatures "
           "ORDER BY rowid";
}
}
