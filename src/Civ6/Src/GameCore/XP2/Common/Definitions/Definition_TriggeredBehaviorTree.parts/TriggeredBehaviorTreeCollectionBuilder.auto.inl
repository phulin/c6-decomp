#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.h"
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
