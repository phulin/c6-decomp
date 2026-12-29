#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStartState.parts/DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStartState.h"
namespace GameCore::Definition {
inline const char * DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CivilizationLevels as T1 "
           "inner join DiplomaticStartStates as T2 on T2.OpponentCivLevel = T1.CivilizationLevelType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState * row, const GameCore::Definition::CivilizationLevel * value) {
    row->SetOpponentCivLevelReference(value);
}
}
