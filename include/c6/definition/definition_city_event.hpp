#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::CityEvent
namespace GameCore::Definition {
class CityEvent : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2228420
    CityEvent();
    // XP2 declaration 0x22798c0
    // XP2 declaration 0x22798f0
    virtual ~CityEvent();  // virtual slot 0
    // No separate body
    CityEvent(const GameCore::Definition::CityEvent &);
    // No separate body
    CityEvent(GameCore::Definition::CityEvent &&);
    // No separate body
    GameCore::Definition::CityEvent & operator=(const GameCore::Definition::CityEvent &);
    // No separate body
    GameCore::Definition::CityEvent & operator=(GameCore::Definition::CityEvent &&);
    // XP2 declaration 0x210e160
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2228460
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x210e150
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b53a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b58c0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b230
    const char * GetTypeName() const;
    // No separate body
    const char * GetEventType() const;
    // No separate body
    uint32 GetEventTypeHash() const;
    // XP2 declaration 0x21eed40
    void SetEventType(const char * eventType);
    // XP2 declaration 0x231b200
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
// GameCore::Definition::CityEventCollectionBuilder
namespace GameCore::Definition {
class CityEventCollectionBuilder {
public:
    // XP2 declaration 0x21eed80
    static GameCore::Definition::CityEvent * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eee00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eee10
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
