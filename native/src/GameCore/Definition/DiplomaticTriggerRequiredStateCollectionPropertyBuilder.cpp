#include <utility>
#include "GameCore/Definition/DiplomaticTriggerRequiredStateCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228ca40
const char * DiplomaticTriggerRequiredStateCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticTriggers_RequiredStates as T2 on T2.RequiredState = T1.StateType "
           "inner join DiplomaticTriggers as T3 on T3.TriggerType = T2.TriggerType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228ca80
void DiplomaticTriggerRequiredStateCollectionPropertyBuilder::AssignProperty(DiplomaticTrigger * diplomaticTrigger, DiplomaticStateReferenceCollection && requiredStateCollection) {
    diplomaticTrigger->SetRequiredStateCollection(std::move(requiredStateCollection));
}

} // namespace GameCore::Definition
