#include "GameCore/Definition/DiplomaticStateActionTransitionStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/diplomatic_state_action.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228c990
const char* DiplomaticStateActionTransitionStateReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticStateActions as T2 on T2.TransitionToState = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228c9a0
void DiplomaticStateActionTransitionStateReferencePropertyBuilder::AssignProperty(
    DiplomaticStateAction* row, const DiplomaticState* value) {
    row->SetTransitionStateReference(value);
}

} // namespace GameCore::Definition
