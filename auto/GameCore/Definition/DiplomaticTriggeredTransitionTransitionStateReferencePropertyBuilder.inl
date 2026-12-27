#pragma once
#include "GameCore/Definition/DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticTriggeredTransitions as T2 on T2.TransitionState = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * row, const GameCore::Definition::DiplomaticState * value) {
    row->SetTransitionStateReference(value);
}
}
