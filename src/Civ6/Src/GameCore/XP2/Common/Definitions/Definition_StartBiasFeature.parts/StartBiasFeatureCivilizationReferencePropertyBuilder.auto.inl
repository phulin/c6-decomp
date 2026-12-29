#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasFeature.parts/StartBiasFeatureCivilizationReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasFeature.h"
namespace GameCore::Definition {
inline const char * StartBiasFeatureCivilizationReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join StartBiasFeatures as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void StartBiasFeatureCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasFeature * row, const GameCore::Definition::Civilization * value) {
    row->SetCivilizationReference(value);
}
}
