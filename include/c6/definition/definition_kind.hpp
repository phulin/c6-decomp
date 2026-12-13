#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Kind
namespace GameCore::Definition {
class Kind : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x223d900
    Kind();
    // XP2 declaration 0x227dac0
    // XP2 declaration 0x227daf0
    virtual ~Kind();  // virtual slot 0
    // No separate body
    Kind(const GameCore::Definition::Kind &);
    // No separate body
    Kind(GameCore::Definition::Kind &&);
    // No separate body
    GameCore::Definition::Kind & operator=(const GameCore::Definition::Kind &);
    // No separate body
    GameCore::Definition::Kind & operator=(GameCore::Definition::Kind &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223d940
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e1f50
    void SetCollectionIndex(uint32 index);
    // No separate body
    int32 GetHash() const;
    // XP2 declaration 0x223d950
    void SetHash(int32 hash);
    // No separate body
    const char * GetKind() const;
    // XP2 declaration 0x2201270
    void SetKind(const char * kind);
    // XP2 declaration 0x231cc80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_Hash;  // offset 0x18
    String::Basic m_Kind;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::KindCollectionBuilder
namespace GameCore::Definition {
class KindCollectionBuilder {
public:
    // XP2 declaration 0x2201290
    static GameCore::Definition::Kind * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201330
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201340
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
