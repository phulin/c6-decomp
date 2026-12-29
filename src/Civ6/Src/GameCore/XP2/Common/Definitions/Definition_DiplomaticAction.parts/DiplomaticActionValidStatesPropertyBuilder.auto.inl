#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticActionValidStatesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
namespace GameCore::Definition {
inline const char * DiplomaticActionValidStatesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticStateActions as T2 on T2.StateType = T1.StateType "
           "inner join DiplomaticActions as T3 on T3.DiplomaticActionType = T2.DiplomaticActionType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DiplomaticActionValidStatesPropertyBuilder::AssignProperty(DiplomaticAction * diplomaticAction, DiplomaticStateReferenceCollection && validStates) {
    diplomaticAction->SetValidStates(std::move(validStates));
}
}
