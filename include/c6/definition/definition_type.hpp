#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Type
namespace GameCore::Definition {
class Type : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22732b0
    Type();
    // XP2 declaration 0x2281140
    // XP2 declaration 0x2281170
    virtual ~Type();  // virtual slot 0
    // No separate body
    Type(const GameCore::Definition::Type &);
    // No separate body
    Type(GameCore::Definition::Type &&);
    // No separate body
    GameCore::Definition::Type & operator=(const GameCore::Definition::Type &);
    // No separate body
    GameCore::Definition::Type & operator=(GameCore::Definition::Type &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2273310
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230eeb0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x230f3e0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ec70
    const char * GetTypeName() const;
    // No separate body
    int32 GetHash() const;
    // XP2 declaration 0x2273320
    void SetHash(int32 hash);
    // No separate body
    const char * GetKind() const;
    // XP2 declaration 0x221ae00
    void SetKind(const char * kind);
    // No separate body
    const char * GetType() const;
    // XP2 declaration 0x221ae20
    void SetType(const char * type);
    // XP2 declaration 0x231ec40
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_TypeHash;  // offset 0x18
    int32 m_Hash;  // offset 0x1c
    String::Basic m_Kind;  // offset 0x20
    String::Basic m_Type;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TypeCollectionBuilder
namespace GameCore::Definition {
class TypeCollectionBuilder {
public:
    // XP2 declaration 0x221ae60
    static GameCore::Definition::Type * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221af20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221af30
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
