#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Flavor
namespace GameCore::Definition {
class Flavor : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2235050
    Flavor();
    // XP2 declaration 0x227c090
    // XP2 declaration 0x227c0c0
    virtual ~Flavor();  // virtual slot 0
    // No separate body
    Flavor(const GameCore::Definition::Flavor &);
    // No separate body
    Flavor(GameCore::Definition::Flavor &&);
    // No separate body
    GameCore::Definition::Flavor & operator=(const GameCore::Definition::Flavor &);
    // No separate body
    GameCore::Definition::Flavor & operator=(GameCore::Definition::Flavor &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2235090
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cd590
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22cdac0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c0d0
    const char * GetTypeName() const;
    // No separate body
    const char * GetFlavorType() const;
    // No separate body
    uint32 GetFlavorTypeHash() const;
    // XP2 declaration 0x21f9970
    void SetFlavorType(const char * flavorType);
    // XP2 declaration 0x231c0a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_FlavorTypeHash;  // offset 0x18
    String::Basic m_FlavorType;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::FlavorCollectionBuilder
namespace GameCore::Definition {
class FlavorCollectionBuilder {
public:
    // XP2 declaration 0x21f99b0
    static GameCore::Definition::Flavor * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9a30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9a40
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
