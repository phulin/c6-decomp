#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAbilityModifier
namespace GameCore::Definition {
class UnitAbilityModifier : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2275410
    UnitAbilityModifier();
    // XP2 declaration 0x22814e0
    // XP2 declaration 0x2281510
    virtual ~UnitAbilityModifier();  // virtual slot 0
    // No separate body
    UnitAbilityModifier(const GameCore::Definition::UnitAbilityModifier &);
    // No separate body
    UnitAbilityModifier(GameCore::Definition::UnitAbilityModifier &&);
    // No separate body
    GameCore::Definition::UnitAbilityModifier & operator=(const GameCore::Definition::UnitAbilityModifier &);
    // No separate body
    GameCore::Definition::UnitAbilityModifier & operator=(GameCore::Definition::UnitAbilityModifier &&);
    // XP2 declaration 0x2324a40
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2275470
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2312570
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20dfbf0
    const char * GetModifierId() const;
    // XP2 declaration 0x221c420
    void SetModifierId(const char * modifierId);
    // No separate body
    const char * GetUnitAbilityType() const;
    // XP2 declaration 0x221c440
    void SetUnitAbilityType(const char * unitAbilityType);
    // XP2 declaration 0x231eec0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ModifierId;  // offset 0x18
    String::Basic m_UnitAbilityType;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAbilityModifierCollectionBuilder
namespace GameCore::Definition {
class UnitAbilityModifierCollectionBuilder {
public:
    // XP2 declaration 0x221c460
    static GameCore::Definition::UnitAbilityModifier * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c500
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c510
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
