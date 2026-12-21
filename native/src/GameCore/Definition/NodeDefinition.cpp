#include "String/BasicT.inl"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2241010
void GameCore::Definition::NodeDefinition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2241020
void GameCore::Definition::NodeDefinition::SetNodeId(int32 nodeId) {
    this->m_NodeId = nodeId;
}

// Linux XP2 RVA 0x2241030
void GameCore::Definition::NodeDefinition::SetShapeId(int32 shapeId) {
    this->m_ShapeId = shapeId;
}

// Linux XP2 RVA 0x22edca0
void GameCore::Definition::NodeDefinition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22ee1d0
uint32 GameCore::Definition::NodeDefinition::GetTypeHash() const {
    return m_NodeTypeHash;
}

// Linux XP2 RVA 0x26ef090
uint32 GameCore::Definition::NodeDefinition::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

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

// Linux XP2 RVA 0x231d340
void NodeDefinition::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d370
const char * NodeDefinition::GetTypeName() const {
    return m_NodeType.c_str();
}

// Linux XP2 RVA 0x26b8600
const char * NodeDefinition::GetNodeType() const {
    return m_NodeType.c_str();
}

// Linux XP2 RVA 0x2240fb0
NodeDefinition::NodeDefinition() = default;

// Linux XP2 RVA 0x227e6f0
// Linux XP2 RVA 0x227e720
NodeDefinition::~NodeDefinition() = default;

} // namespace GameCore::Definition
