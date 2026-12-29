#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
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
