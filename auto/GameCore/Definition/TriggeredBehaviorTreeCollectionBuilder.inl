#pragma once
#include "GameCore/Definition/TriggeredBehaviorTreeCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * TriggeredBehaviorTreeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TriggeredBehaviorTrees";
}
}
namespace GameCore::Definition {
inline const char * TriggeredBehaviorTreeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AIEvent, OperationName, Priority, TreeName, TriggerType FROM TriggeredBehaviorTrees "
           "ORDER BY rowid";
}
}
