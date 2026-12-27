#pragma once
#include "GameCore/Definition/StartBiasFeatureFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/StartBiasFeature.hpp"
namespace GameCore::Definition {
inline const char * StartBiasFeatureFeatureReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join StartBiasFeatures as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void StartBiasFeatureFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasFeature * row, const GameCore::Definition::Feature * value) {
    row->SetFeatureReference(value);
}
}
