#pragma once
#include "GameCore/Definition/DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CivilizationLevels as T1 "
           "inner join DiplomaticStartStates as T2 on T2.PlayerCivLevel = T1.CivilizationLevelType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState * row, const GameCore::Definition::CivilizationLevel * value) {
    row->SetPlayerCivLevelReference(value);
}
}
