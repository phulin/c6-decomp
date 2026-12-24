#include <utility>
#include "GameCore/Definition/DiplomaticStateValidActionsPropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228c910
const char * DiplomaticStateValidActionsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStateActions as T1 "
           "inner join DiplomaticStates as T2 on T2.StateType = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228c920
void DiplomaticStateValidActionsPropertyBuilder::AssignProperty(DiplomaticState * diplomaticState, DiplomaticStateActionReferenceCollection && validActions) {
    diplomaticState->SetValidActions(std::move(validActions));
}

} // namespace GameCore::Definition
