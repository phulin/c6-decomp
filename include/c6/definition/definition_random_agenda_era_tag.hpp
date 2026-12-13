#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaEraTag
namespace GameCore::Definition {
class RandomAgendaEraTag : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2244650
    RandomAgendaEraTag();
    // XP2 declaration 0x227f1c0
    // XP2 declaration 0x227f1f0
    virtual ~RandomAgendaEraTag();  // virtual slot 0
    // No separate body
    RandomAgendaEraTag(const GameCore::Definition::RandomAgendaEraTag &);
    // No separate body
    RandomAgendaEraTag(GameCore::Definition::RandomAgendaEraTag &&);
    // No separate body
    GameCore::Definition::RandomAgendaEraTag & operator=(const GameCore::Definition::RandomAgendaEraTag &);
    // No separate body
    GameCore::Definition::RandomAgendaEraTag & operator=(GameCore::Definition::RandomAgendaEraTag &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22446b0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f74b0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetAgendaTag() const;
    // XP2 declaration 0x2207fb0
    void SetAgendaTag(const char * agendaTag);
    // No separate body
    const char * GetEraType() const;
    // XP2 declaration 0x2207fd0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x231d950
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_AgendaTag;  // offset 0x18
    String::Basic m_EraType;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaEraTagCollectionBuilder
namespace GameCore::Definition {
class RandomAgendaEraTagCollectionBuilder {
public:
    // XP2 declaration 0x2207ff0
    static GameCore::Definition::RandomAgendaEraTag * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2208090
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22080a0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
