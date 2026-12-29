#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.parts/TriggeredBehaviorTreeTreeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.h"
namespace GameCore::Definition {
inline const char * TriggeredBehaviorTreeTreeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BehaviorTrees as T1 "
           "inner join TriggeredBehaviorTrees as T2 on T2.TreeName = T1.TreeName "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void TriggeredBehaviorTreeTreeReferencePropertyBuilder::AssignProperty(GameCore::Definition::TriggeredBehaviorTree * row, const GameCore::Definition::BehaviorTree * value) {
    row->SetTreeReference(value);
}
}
