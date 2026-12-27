#pragma once
#include "GameCore/Definition/StartBiasFeatureCivilizationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/StartBiasFeature.hpp"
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
