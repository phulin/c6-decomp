#pragma once
#include "GameCore/Definition/DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticTriggers as T1 "
           "inner join DiplomaticTriggeredTransitions as T2 on T2.TriggerType = T1.TriggerType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * row, const GameCore::Definition::DiplomaticTrigger * value) {
    row->SetTriggerReference(value);
}
}
