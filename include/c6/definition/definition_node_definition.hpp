#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::NodeDefinition
namespace GameCore::Definition {
class NodeDefinition : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2240fb0
    NodeDefinition();
    // XP2 declaration 0x227e6f0
    // XP2 declaration 0x227e720
    virtual ~NodeDefinition();  // virtual slot 0
    // No separate body
    NodeDefinition(const GameCore::Definition::NodeDefinition &);
    // No separate body
    NodeDefinition(GameCore::Definition::NodeDefinition &&);
    // No separate body
    GameCore::Definition::NodeDefinition & operator=(const GameCore::Definition::NodeDefinition &);
    // No separate body
    GameCore::Definition::NodeDefinition & operator=(GameCore::Definition::NodeDefinition &&);
    // No separate body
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
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x2204770
    void SetDescription(const char * description);
    // No separate body
    int32 GetNodeId() const;
    // XP2 declaration 0x2241020
    void SetNodeId(int32 nodeId);
    // XP2 declaration 0x26b8600
    const char * GetNodeType() const;
    // No separate body
    uint32 GetNodeTypeHash() const;
    // XP2 declaration 0x2204790
    void SetNodeType(const char * nodeType);
    // No separate body
    int32 GetShapeId() const;
    // XP2 declaration 0x2241030
    void SetShapeId(int32 shapeId);
    // XP2 declaration 0x231d340
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_NodeTypeHash;  // offset 0x18
    int32 m_NodeId;  // offset 0x1c
    int32 m_ShapeId;  // offset 0x20
    String::Basic m_Description;  // offset 0x28
    String::Basic m_NodeType;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NodeDefinitionCollectionBuilder
namespace GameCore::Definition {
class NodeDefinitionCollectionBuilder {
public:
    // XP2 declaration 0x22047d0
    static GameCore::Definition::NodeDefinition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22048b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22048c0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
