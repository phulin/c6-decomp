#include "GameCore/Definition/DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228cb30
const char * DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticTriggeredTransitions as T2 on T2.TransitionState = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228cb40
void DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * row, const GameCore::Definition::DiplomaticState * value) {
    row->SetTransitionStateReference(value);
}

} // namespace GameCore::Definition
