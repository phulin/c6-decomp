#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::AiEvent
namespace GameCore::Definition {
class AiEvent : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2221480
    AiEvent();
    // XP2 declaration 0x22783f0
    // XP2 declaration 0x2278420
    virtual ~AiEvent();  // virtual slot 0
    // No separate body
    AiEvent(const GameCore::Definition::AiEvent &);
    // No separate body
    AiEvent(GameCore::Definition::AiEvent &&);
    // No separate body
    GameCore::Definition::AiEvent & operator=(const GameCore::Definition::AiEvent &);
    // No separate body
    GameCore::Definition::AiEvent & operator=(GameCore::Definition::AiEvent &&);
    // XP2 declaration 0x23236f0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22214c0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2112150
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a8760
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22a8c80
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231aab0
    const char * GetTypeName() const;
    // XP2 declaration 0x26e6190
    const char * GetEventType() const;
    // No separate body
    uint32 GetEventTypeHash() const;
    // XP2 declaration 0x21e8770
    void SetEventType(const char * eventType);
    // XP2 declaration 0x231aa80
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_EventTypeHash;  // offset 0x18
    String::Basic m_EventType;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AiEventCollectionBuilder
namespace GameCore::Definition {
class AiEventCollectionBuilder {
public:
    // XP2 declaration 0x21e87b0
    static GameCore::Definition::AiEvent * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8830
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8840
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
