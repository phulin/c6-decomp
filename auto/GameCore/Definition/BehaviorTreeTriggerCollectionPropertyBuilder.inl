#pragma once
#include "GameCore/Definition/BehaviorTreeTriggerCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
namespace GameCore::Definition {
inline const char * BehaviorTreeTriggerCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from TriggeredBehaviorTrees as T1 "
           "inner join BehaviorTrees as T2 on T2.TreeName = T1.TreeName "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BehaviorTreeTriggerCollectionPropertyBuilder::AssignProperty(BehaviorTree * behaviorTree, TriggeredBehaviorTreeReferenceCollection && triggerCollection) {
    behaviorTree->SetTriggerCollection(std::move(triggerCollection));
}
}
