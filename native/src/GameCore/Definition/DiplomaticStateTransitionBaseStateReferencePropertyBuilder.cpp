#include "GameCore/Definition/DiplomaticStateTransitionBaseStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228c9c0
const char * DiplomaticStateTransitionBaseStateReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticStateTransitions as T2 on T2.BaseState = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228c9f0
void DiplomaticStateTransitionBaseStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStateTransition * row, const GameCore::Definition::DiplomaticState * value) {
    row->SetBaseStateReference(value);
}

} // namespace GameCore::Definition
