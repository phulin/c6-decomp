#include "GameCore/Definition/DiplomaticStateTransitionTransitionStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/diplomatic_state_transition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228ca10
const char* DiplomaticStateTransitionTransitionStateReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticStateTransitions as T2 on T2.TransitionState = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228ca20
void DiplomaticStateTransitionTransitionStateReferencePropertyBuilder::AssignProperty(
    DiplomaticStateTransition* row, const DiplomaticState* value) {
    row->SetTransitionStateReference(value);
}

} // namespace GameCore::Definition
