#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::CorporationName
namespace GameCore::Definition {
class CorporationName : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x222b4a0
    CorporationName();
    // XP2 declaration 0x227a420
    // XP2 declaration 0x227a450
    virtual ~CorporationName();  // virtual slot 0
    // No separate body
    CorporationName(const GameCore::Definition::CorporationName &);
    // No separate body
    CorporationName(GameCore::Definition::CorporationName &&);
    // No separate body
    GameCore::Definition::CorporationName & operator=(const GameCore::Definition::CorporationName &);
    // No separate body
    GameCore::Definition::CorporationName & operator=(GameCore::Definition::CorporationName &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222b500
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bafa0
    void SetCollectionIndex(uint32 index);
    // No separate body
    int32 GetID() const;
    // XP2 declaration 0x222b510
    void SetID(int32 iD);
    // No separate body
    const char * GetNameType() const;
    // XP2 declaration 0x21f1a30
    void SetNameType(const char * nameType);
    // No separate body
    const char * GetTextKey() const;
    // XP2 declaration 0x21f1a50
    void SetTextKey(const char * textKey);
    // XP2 declaration 0x231b5d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_ID;  // offset 0x18
    String::Basic m_NameType;  // offset 0x20
    String::Basic m_TextKey;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CorporationNameCollectionBuilder
namespace GameCore::Definition {
class CorporationNameCollectionBuilder {
public:
    // XP2 declaration 0x21f1a70
    static GameCore::Definition::CorporationName * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f1b30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f1b40
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
