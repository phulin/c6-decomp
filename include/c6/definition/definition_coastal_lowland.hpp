#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::CoastalLowland
namespace GameCore::Definition {
class CoastalLowland : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x222a860
    CoastalLowland();
    // XP2 declaration 0x227a140
    // XP2 declaration 0x227a190
    virtual ~CoastalLowland();  // virtual slot 0
    // No separate body
    CoastalLowland(const GameCore::Definition::CoastalLowland &);
    // No separate body
    CoastalLowland(GameCore::Definition::CoastalLowland &&);
    // No separate body
    GameCore::Definition::CoastalLowland & operator=(const GameCore::Definition::CoastalLowland &);
    // No separate body
    GameCore::Definition::CoastalLowland & operator=(GameCore::Definition::CoastalLowland &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222a910
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295e880  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b8e40
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b9370  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b490
    const char * GetTypeName() const;
    // No separate body
    const char * GetCoastalLowlandType() const;
    // No separate body
    uint32 GetCoastalLowlandTypeHash() const;
    // XP2 declaration 0x21f0270
    void SetCoastalLowlandType(const char * coastalLowlandType);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21f02b0
    void SetDescription(const char * description);
    // No separate body
    const char * GetFloodedEvent() const;
    // XP2 declaration 0x2974470  stock definition
    uint32 GetFloodedEventHash() const;
    // XP2 declaration 0x21f02d0
    void SetFloodedEvent(const char * floodedEvent);
    // XP2 declaration 0x295e9f0
    const char * GetName() const;
    // XP2 declaration 0x21f0310
    void SetName(const char * name);
    // No separate body
    const char * GetSubmergedEvent() const;
    // XP2 declaration 0x2974480  stock definition
    uint32 GetSubmergedEventHash() const;
    // XP2 declaration 0x21f0330
    void SetSubmergedEvent(const char * submergedEvent);
    // XP2 declaration 0x231b460
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_CoastalLowlandTypeHash;  // offset 0x18
    uint32 m_FloodedEventHash;  // offset 0x1c
    uint32 m_SubmergedEventHash;  // offset 0x20
    String::Basic m_CoastalLowlandType;  // offset 0x28
    String::Basic m_Description;  // offset 0x30
    String::Basic m_FloodedEvent;  // offset 0x38
    String::Basic m_Name;  // offset 0x40
    String::Basic m_SubmergedEvent;  // offset 0x48
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CoastalLowlandCollectionBuilder
namespace GameCore::Definition {
class CoastalLowlandCollectionBuilder {
public:
    // XP2 declaration 0x21f0370
    static GameCore::Definition::CoastalLowland * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0470
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0480
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
