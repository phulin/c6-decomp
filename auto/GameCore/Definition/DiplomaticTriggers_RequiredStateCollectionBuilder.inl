#pragma once
#include "GameCore/Definition/DiplomaticTriggers_RequiredStateCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticTriggers_RequiredStateCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticTriggers_RequiredStates";
}
}
namespace GameCore::Definition {
inline const char * DiplomaticTriggers_RequiredStateCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, RequiredState, TriggerType FROM DiplomaticTriggers_RequiredStates ORDER BY rowid";
}
}
