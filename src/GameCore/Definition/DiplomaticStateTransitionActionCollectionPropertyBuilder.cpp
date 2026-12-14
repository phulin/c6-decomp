#include "GameCore/Definition/DiplomaticStateTransitionActionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/diplomatic_state.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228c1f0
const char* DiplomaticStateTransitionActionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStateActions as T1 "
           "inner join DiplomaticStates as T2 on T2.StateType = T1.TransitionToState "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228c2a0
void DiplomaticStateTransitionActionCollectionPropertyBuilder::AssignProperty(
    DiplomaticState* row, DiplomaticStateActionReferenceCollection&& value) {
    row->SetTransitionActionCollection(std::move(value));
}

} // namespace GameCore::Definition
