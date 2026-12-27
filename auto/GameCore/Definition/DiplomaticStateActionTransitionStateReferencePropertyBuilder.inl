#pragma once
#include "GameCore/Definition/DiplomaticStateActionTransitionStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticStateActionTransitionStateReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticStateActions as T2 on T2.TransitionToState = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DiplomaticStateActionTransitionStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateAction * row, const GameCore::Definition::DiplomaticState * value) {
    row->SetTransitionStateReference(value);
}
}
