#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasFeature.parts/StartBiasFeatureFeatureReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasFeature.h"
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
