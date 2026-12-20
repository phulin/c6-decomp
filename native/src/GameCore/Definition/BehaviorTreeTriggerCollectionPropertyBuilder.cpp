#include "GameCore/Definition/BehaviorTreeTriggerCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2283d00
const char * BehaviorTreeTriggerCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from TriggeredBehaviorTrees as T1 "
           "inner join BehaviorTrees as T2 on T2.TreeName = T1.TreeName "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

} // namespace GameCore::Definition
