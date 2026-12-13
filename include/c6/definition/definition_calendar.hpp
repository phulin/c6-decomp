#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Calendar
namespace GameCore::Definition {
class Calendar : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22283b0
    Calendar();
    // XP2 declaration 0x2279870
    // XP2 declaration 0x22798a0
    virtual ~Calendar();  // virtual slot 0
    // No separate body
    Calendar(const GameCore::Definition::Calendar &);
    // No separate body
    Calendar(GameCore::Definition::Calendar &&);
    // No separate body
    GameCore::Definition::Calendar & operator=(const GameCore::Definition::Calendar &);
    // No separate body
    GameCore::Definition::Calendar & operator=(GameCore::Definition::Calendar &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2228410
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b4b70
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b50a0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b1d0
    const char * GetTypeName() const;
    // No separate body
    const char * GetCalendarType() const;
    // No separate body
    uint32 GetCalendarTypeHash() const;
    // XP2 declaration 0x21eebc0
    void SetCalendarType(const char * calendarType);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21eec00
    void SetDescription(const char * description);
    // XP2 declaration 0x231b1a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_CalendarTypeHash;  // offset 0x18
    String::Basic m_CalendarType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CalendarCollectionBuilder
namespace GameCore::Definition {
class CalendarCollectionBuilder {
public:
    // XP2 declaration 0x21eec60
    static GameCore::Definition::Calendar * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eed20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eed30
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
