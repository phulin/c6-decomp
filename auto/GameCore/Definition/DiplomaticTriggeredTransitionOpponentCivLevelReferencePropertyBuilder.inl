#pragma once
#include "GameCore/Definition/DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CivilizationLevels as T1 "
           "inner join DiplomaticTriggeredTransitions as T2 on T2.OpponentCivilizationLevel = T1.CivilizationLevelType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * row, const GameCore::Definition::CivilizationLevel * value) {
    row->SetOpponentCivLevelReference(value);
}
}
