#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::TraitModifier
namespace GameCore::Definition {
class TraitModifier : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2272b40
    TraitModifier();
    // XP2 declaration 0x2280f70
    // XP2 declaration 0x2280fa0
    virtual ~TraitModifier();  // virtual slot 0
    // No separate body
    TraitModifier(const GameCore::Definition::TraitModifier &);
    // No separate body
    TraitModifier(GameCore::Definition::TraitModifier &&);
    // No separate body
    GameCore::Definition::TraitModifier & operator=(const GameCore::Definition::TraitModifier &);
    // No separate body
    GameCore::Definition::TraitModifier & operator=(GameCore::Definition::TraitModifier &&);
    // XP2 declaration 0x23233a0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2272ba0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230d000
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetModifierId() const;
    // XP2 declaration 0x29156b0
    uint32 GetModifierIdHash() const;
    // XP2 declaration 0x221a380
    void SetModifierId(const char * modifierId);
    // No separate body
    const char * GetTraitType() const;
    // XP2 declaration 0x221a3c0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x231eac0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_ModifierIdHash;  // offset 0x18
    String::Basic m_ModifierId;  // offset 0x20
    String::Basic m_TraitType;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TraitModifierCollectionBuilder
namespace GameCore::Definition {
class TraitModifierCollectionBuilder {
public:
    // XP2 declaration 0x221a3e0
    static GameCore::Definition::TraitModifier * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221a480
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221a490
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
