#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticStateValidActionsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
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
