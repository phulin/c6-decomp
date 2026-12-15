#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204770
void NodeDefinition::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2204790
void NodeDefinition::SetNodeType(const char* nodeType) {
    m_NodeType = nodeType ? nodeType : "";
    m_NodeTypeHash = nodeType ? GameCore::Utilities::MakeHash(nodeType) : 0;
}

// Linux XP2 RVA 0x2240fb0
NodeDefinition::NodeDefinition() = default;

// Linux XP2 RVA 0x227e6f0
// Linux XP2 RVA 0x227e720
NodeDefinition::~NodeDefinition() = default;

// Linux XP2 RVA 0x231d340
void NodeDefinition::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d370
const char* NodeDefinition::GetTypeName() const {
    return m_NodeType.c_str();
}

// Linux XP2 RVA 0x26b8600
const char* NodeDefinition::GetNodeType() const {
    return m_NodeType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2241010
    void NodeDefinition::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x26ef090
    [[nodiscard]] std::uint32_t NodeDefinition::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22edca0
    void NodeDefinition::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22ee1d0
    [[nodiscard]] std::uint32_t NodeDefinition::GetTypeHash() const { return m_NodeTypeHash; }

    // Linux XP2 RVA 0x2241020
    void NodeDefinition::SetNodeId(std::int32_t nodeId) { m_NodeId = nodeId; }

    // Linux XP2 RVA 0x2241030
    void NodeDefinition::SetShapeId(std::int32_t shapeId) { m_ShapeId = shapeId; }

}
