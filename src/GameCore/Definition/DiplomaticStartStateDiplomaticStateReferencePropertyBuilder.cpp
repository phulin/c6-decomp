#include "GameCore/Definition/DiplomaticStartStateDiplomaticStateReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228c0f0
const char * DiplomaticStartStateDiplomaticStateReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticStartStates as T2 on T2.DiplomaticStateType = T1.StateType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228c120
void DiplomaticStartStateDiplomaticStateReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticStartState * row, const GameCore::Definition::DiplomaticState * value) {
    row->SetDiplomaticStateReference(value);
}

} // namespace GameCore::Definition
