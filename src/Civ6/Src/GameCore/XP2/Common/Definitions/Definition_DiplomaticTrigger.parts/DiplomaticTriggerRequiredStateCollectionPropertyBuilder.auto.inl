#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTrigger.parts/DiplomaticTriggerRequiredStateCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTrigger.h"
namespace GameCore::Definition {
inline const char * DiplomaticTriggerRequiredStateCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStates as T1 "
           "inner join DiplomaticTriggers_RequiredStates as T2 on T2.RequiredState = T1.StateType "
           "inner join DiplomaticTriggers as T3 on T3.TriggerType = T2.TriggerType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DiplomaticTriggerRequiredStateCollectionPropertyBuilder::AssignProperty(DiplomaticTrigger * diplomaticTrigger, DiplomaticStateReferenceCollection && requiredStateCollection) {
    diplomaticTrigger->SetRequiredStateCollection(std::move(requiredStateCollection));
}
}
