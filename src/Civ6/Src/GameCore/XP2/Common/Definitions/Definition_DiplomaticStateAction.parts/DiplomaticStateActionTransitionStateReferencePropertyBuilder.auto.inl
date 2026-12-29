#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.parts/DiplomaticStateActionTransitionStateReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.h"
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
