#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkModifier
namespace GameCore::Definition {
class GreatWorkModifier : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2238f20
    GreatWorkModifier();
    // XP2 declaration 0x227ce80
    // XP2 declaration 0x227ceb0
    virtual ~GreatWorkModifier();  // virtual slot 0
    // No separate body
    GreatWorkModifier(const GameCore::Definition::GreatWorkModifier &);
    // No separate body
    GreatWorkModifier(GameCore::Definition::GreatWorkModifier &&);
    // No separate body
    GameCore::Definition::GreatWorkModifier & operator=(const GameCore::Definition::GreatWorkModifier &);
    // No separate body
    GameCore::Definition::GreatWorkModifier & operator=(GameCore::Definition::GreatWorkModifier &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2238f80
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22da6b0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetGreatWorkType() const;
    // XP2 declaration 0x21fd960
    void SetGreatWorkType(const char * greatWorkType);
    // No separate body
    const char * GetModifierID() const;
    // XP2 declaration 0x21fd980
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x231c880
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_GreatWorkType;  // offset 0x18
    String::Basic m_ModifierID;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkModifierCollectionBuilder
namespace GameCore::Definition {
class GreatWorkModifierCollectionBuilder {
public:
    // XP2 declaration 0x21fd9a0
    static GameCore::Definition::GreatWorkModifier * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fda40
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fda50
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
