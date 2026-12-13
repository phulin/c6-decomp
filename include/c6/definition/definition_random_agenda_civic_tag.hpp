#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaCivicTag
namespace GameCore::Definition {
class RandomAgendaCivicTag : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22445e0
    RandomAgendaCivicTag();
    // XP2 declaration 0x227f170
    // XP2 declaration 0x227f1a0
    virtual ~RandomAgendaCivicTag();  // virtual slot 0
    // No separate body
    RandomAgendaCivicTag(const GameCore::Definition::RandomAgendaCivicTag &);
    // No separate body
    RandomAgendaCivicTag(GameCore::Definition::RandomAgendaCivicTag &&);
    // No separate body
    GameCore::Definition::RandomAgendaCivicTag & operator=(const GameCore::Definition::RandomAgendaCivicTag &);
    // No separate body
    GameCore::Definition::RandomAgendaCivicTag & operator=(GameCore::Definition::RandomAgendaCivicTag &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2244640
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f71b0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetAgendaTag() const;
    // XP2 declaration 0x2207eb0
    void SetAgendaTag(const char * agendaTag);
    // No separate body
    const char * GetCivicType() const;
    // XP2 declaration 0x2207ed0
    void SetCivicType(const char * civicType);
    // XP2 declaration 0x231d920
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_AgendaTag;  // offset 0x18
    String::Basic m_CivicType;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaCivicTagCollectionBuilder
namespace GameCore::Definition {
class RandomAgendaCivicTagCollectionBuilder {
public:
    // XP2 declaration 0x2207ef0
    static GameCore::Definition::RandomAgendaCivicTag * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207f90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207fa0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
