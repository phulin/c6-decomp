#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.parts/Improvement_ValidFeatureFeatureReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.h"
namespace GameCore::Definition {
inline const char * Improvement_ValidFeatureFeatureReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Improvement_ValidFeatures as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Improvement_ValidFeatureFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidFeature * row, const GameCore::Definition::Feature * value) {
    row->SetFeatureReference(value);
}
}
