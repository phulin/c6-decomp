#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class NodeDefinition : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2241010
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x26ef090
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22edca0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22ee1d0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NodeTypeHash; }
    // Linux XP2 RVA 0x2241020
    void SetNodeId(std::int32_t nodeId) { m_NodeId = nodeId; }
    // Linux XP2 RVA 0x2241030
    void SetShapeId(std::int32_t shapeId) { m_ShapeId = shapeId; }

    // XP2 declaration 0x2204770
    void SetDescription(const char * description);
    // XP2 declaration 0x2204790
    void SetNodeType(const char * nodeType);
    NodeDefinition();
    virtual ~NodeDefinition();
    // XP2 declaration 0x231d340
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d370
    const char * GetTypeName() const;
    // XP2 declaration 0x26b8600
    const char * GetNodeType() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_NodeTypeHash;  // 0x18
    std::int32_t m_NodeId;  // 0x1c
    std::int32_t m_ShapeId;  // 0x20
    std::string m_Description;  // 0x28
    std::string m_NodeType;  // 0x30
};

} // namespace GameCore::Definition
