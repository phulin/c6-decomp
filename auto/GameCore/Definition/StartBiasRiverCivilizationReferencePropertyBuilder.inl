#pragma once
#include "GameCore/Definition/StartBiasRiverCivilizationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/StartBiasRiver.hpp"
namespace GameCore::Definition {
inline const char * StartBiasRiverCivilizationReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join StartBiasRivers as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void StartBiasRiverCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasRiver * row, const GameCore::Definition::Civilization * value) {
    row->SetCivilizationReference(value);
}
}
