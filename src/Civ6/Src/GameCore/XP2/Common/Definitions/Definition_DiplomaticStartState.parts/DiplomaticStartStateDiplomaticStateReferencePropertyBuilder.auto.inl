#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStartState.parts/DiplomaticStartStateDiplomaticStateReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStartState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
namespace GameCore::Definition {
inline const char * DiplomaticStartStateDiplomaticStateReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticStartStates as T2 on T2.DiplomaticStateType = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DiplomaticStartStateDiplomaticStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState * row, const GameCore::Definition::DiplomaticState * value) {
    row->SetDiplomaticStateReference(value);
}
}
