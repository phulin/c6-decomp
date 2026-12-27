#pragma once
#include "GameCore/Definition/NodeDefinitionCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * NodeDefinitionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NodeDefinitions";
}
}
namespace GameCore::Definition {
inline const char * NodeDefinitionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, NodeId, NodeType, ShapeId FROM NodeDefinitions ORDER BY rowid";
}
}
