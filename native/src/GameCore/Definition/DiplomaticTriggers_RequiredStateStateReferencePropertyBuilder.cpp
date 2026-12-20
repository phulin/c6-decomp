#include "GameCore/Definition/DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticTriggers_RequiredState.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228cbe0
const char * DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticTriggers_RequiredStates as T2 on T2.RequiredState = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228cc20
void DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTriggers_RequiredState * row, const GameCore::Definition::DiplomaticState * value) {
    row->SetStateReference(value);
}

} // namespace GameCore::Definition
