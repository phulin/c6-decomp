#pragma once
#include "GameCore/Definition/BehaviorTreeCollectionBuilder.hpp"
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
