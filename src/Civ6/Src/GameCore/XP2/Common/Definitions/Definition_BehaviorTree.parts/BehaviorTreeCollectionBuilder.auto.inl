#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BehaviorTree.h"
namespace GameCore::Definition {
inline const char * BehaviorTreeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BehaviorTrees";
}
}
namespace GameCore::Definition {
inline const char * BehaviorTreeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TreeName FROM BehaviorTrees ORDER BY rowid";
}
}
