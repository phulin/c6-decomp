#pragma once
#include "GameCore/Definition/Improvement_ValidFeatureCollectionBuilder.hpp"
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
