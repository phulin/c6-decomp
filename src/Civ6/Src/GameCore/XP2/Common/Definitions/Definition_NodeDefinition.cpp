#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22047d0
GameCore::Definition::NodeDefinition * NodeDefinitionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240fb0
    auto* row = new NodeDefinition();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetNodeId(query->GetInt(2));
    row->SetNodeType(query->GetText(3));
    row->SetShapeId(query->GetInt(4));
    return row;
}

// Linux XP2 RVA 0x2204770
void NodeDefinition::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x2204790
void NodeDefinition::SetNodeType(const char * nodeType) {
    if (nodeType) {
        m_NodeType = nodeType;
        m_NodeTypeHash = GameCore::Utilities::MakeHash(nodeType);
    } else {
        m_NodeType.Empty();
        m_NodeTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22048b0
const char * NodeDefinitionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NodeDefinitions";
}

// Linux XP2 RVA 0x22048c0
const char * NodeDefinitionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, NodeId, NodeType, ShapeId FROM NodeDefinitions ORDER BY rowid";
}

} // namespace GameCore::Definition
