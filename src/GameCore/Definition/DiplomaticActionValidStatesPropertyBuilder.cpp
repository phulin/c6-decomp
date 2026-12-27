#include <utility>
#include "GameCore/Definition/DiplomaticActionValidStatesPropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228bce0
const char * DiplomaticActionValidStatesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticStateActions as T2 on T2.StateType = T1.StateType "
           "inner join DiplomaticActions as T3 on T3.DiplomaticActionType = T2.DiplomaticActionType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228bd70
void DiplomaticActionValidStatesPropertyBuilder::AssignProperty(DiplomaticAction * diplomaticAction, DiplomaticStateReferenceCollection && validStates) {
    diplomaticAction->SetValidStates(std::move(validStates));
}

} // namespace GameCore::Definition
