#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class NodeDefinition final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_NodeTypeHash;
    int32 m_NodeId;
    int32 m_ShapeId;
    ::String::Basic m_Description;
    ::String::Basic m_NodeType;
public:
    // XP2 declaration 0x2240fb0
    NodeDefinition() = default;
    // XP2 declaration 0x227e6f0
    // XP2 declaration 0x227e720
    virtual ~NodeDefinition();
    NodeDefinition(const GameCore::Definition::NodeDefinition &);
    NodeDefinition(GameCore::Definition::NodeDefinition &&);
    GameCore::Definition::NodeDefinition & operator=(const GameCore::Definition::NodeDefinition &);
    GameCore::Definition::NodeDefinition & operator=(GameCore::Definition::NodeDefinition &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2241010
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x26ef090
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22edca0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ee1d0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d370
    const char * GetTypeName() const;
    const char * GetDescription() const;
    // XP2 declaration 0x2204770
    void SetDescription(const char * description);
    int32 GetNodeId() const;
    // XP2 declaration 0x2241020
    void SetNodeId(int32 nodeId);
    // XP2 declaration 0x26b8600
    const char * GetNodeType() const;
    uint32 GetNodeTypeHash() const;
    // XP2 declaration 0x2204790
    void SetNodeType(const char * nodeType);
    int32 GetShapeId() const;
    // XP2 declaration 0x2241030
    void SetShapeId(int32 shapeId);
    // XP2 declaration 0x231d340
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
