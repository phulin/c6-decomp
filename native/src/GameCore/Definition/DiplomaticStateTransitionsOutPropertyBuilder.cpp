#include <utility>
#include "GameCore/Definition/DiplomaticStateTransitionsOutPropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228c590
const char * DiplomaticStateTransitionsOutPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStateTransitions as T1 "
           "inner join DiplomaticStates as T2 on T2.StateType = T1.BaseState "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228c620
void DiplomaticStateTransitionsOutPropertyBuilder::AssignProperty(DiplomaticState * diplomaticState, DiplomaticStateTransitionReferenceCollection && transitionsOut) {
    diplomaticState->SetTransitionsOut(std::move(transitionsOut));
}

} // namespace GameCore::Definition
