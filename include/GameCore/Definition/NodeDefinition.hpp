#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class NodeDefinition : public GameCore::Definition::IProperties {
public:
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetNodeId(std::int32_t nodeId);
    void SetShapeId(std::int32_t shapeId);

    void SetDescription(const char * description);
    void SetNodeType(const char * nodeType);
    NodeDefinition();
    virtual ~NodeDefinition();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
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
