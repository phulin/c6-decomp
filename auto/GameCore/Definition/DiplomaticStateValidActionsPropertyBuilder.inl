#pragma once
#include "GameCore/Definition/DiplomaticStateValidActionsPropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticStateValidActionsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStateActions as T1 "
           "inner join DiplomaticStates as T2 on T2.StateType = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DiplomaticStateValidActionsPropertyBuilder::AssignProperty(DiplomaticState * diplomaticState, DiplomaticStateActionReferenceCollection && validActions) {
    diplomaticState->SetValidActions(std::move(validActions));
}
}
