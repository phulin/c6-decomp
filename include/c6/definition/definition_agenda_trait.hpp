#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaTrait
namespace GameCore::Definition {
class AgendaTrait : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2221130
    AgendaTrait();
    // XP2 declaration 0x2278340
    // XP2 declaration 0x2278370
    virtual ~AgendaTrait();  // virtual slot 0
    // No separate body
    AgendaTrait(const GameCore::Definition::AgendaTrait &);
    // No separate body
    AgendaTrait(GameCore::Definition::AgendaTrait &&);
    // No separate body
    GameCore::Definition::AgendaTrait & operator=(const GameCore::Definition::AgendaTrait &);
    // No separate body
    GameCore::Definition::AgendaTrait & operator=(GameCore::Definition::AgendaTrait &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2221190
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a8150
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetAgendaType() const;
    // XP2 declaration 0x21e8410
    void SetAgendaType(const char * agendaType);
    // No separate body
    const char * GetTraitType() const;
    // XP2 declaration 0x21e8430
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x231aa40
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_AgendaType;  // offset 0x18
    String::Basic m_TraitType;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaTraitCollectionBuilder
namespace GameCore::Definition {
class AgendaTraitCollectionBuilder {
public:
    // XP2 declaration 0x21e8450
    static GameCore::Definition::AgendaTrait * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e84f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8500
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
