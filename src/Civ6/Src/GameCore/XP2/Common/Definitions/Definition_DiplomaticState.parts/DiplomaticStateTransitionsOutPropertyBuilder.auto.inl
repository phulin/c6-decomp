#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticStateTransitionsOutPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
namespace GameCore::Definition {
inline const char * DiplomaticStateTransitionsOutPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStateTransitions as T1 "
           "inner join DiplomaticStates as T2 on T2.StateType = T1.BaseState "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DiplomaticStateTransitionsOutPropertyBuilder::AssignProperty(DiplomaticState * diplomaticState, DiplomaticStateTransitionReferenceCollection && transitionsOut) {
    diplomaticState->SetTransitionsOut(std::move(transitionsOut));
}
}
