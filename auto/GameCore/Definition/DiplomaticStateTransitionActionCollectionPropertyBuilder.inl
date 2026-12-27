#pragma once
#include "GameCore/Definition/DiplomaticStateTransitionActionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticStateTransitionActionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStateActions as T1 "
           "inner join DiplomaticStates as T2 on T2.StateType = T1.TransitionToState "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DiplomaticStateTransitionActionCollectionPropertyBuilder::AssignProperty(DiplomaticState * diplomaticState, DiplomaticStateActionReferenceCollection && transitionActionCollection) {
    diplomaticState->SetTransitionActionCollection(std::move(transitionActionCollection));
}
}
