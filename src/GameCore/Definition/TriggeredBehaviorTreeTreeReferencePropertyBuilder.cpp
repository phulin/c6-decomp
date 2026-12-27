#include "GameCore/Definition/TriggeredBehaviorTreeTreeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2323710
const char * TriggeredBehaviorTreeTreeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BehaviorTrees as T1 "
           "inner join TriggeredBehaviorTrees as T2 on T2.TreeName = T1.TreeName "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2323770
void TriggeredBehaviorTreeTreeReferencePropertyBuilder::AssignProperty(GameCore::Definition::TriggeredBehaviorTree * row, const GameCore::Definition::BehaviorTree * value) {
    row->SetTreeReference(value);
}

} // namespace GameCore::Definition
