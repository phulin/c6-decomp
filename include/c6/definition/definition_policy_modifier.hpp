#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::PolicyModifier
namespace GameCore::Definition {
class PolicyModifier : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2241bb0
    PolicyModifier();
    // XP2 declaration 0x227e940
    // XP2 declaration 0x227e970
    virtual ~PolicyModifier();  // virtual slot 0
    // No separate body
    PolicyModifier(const GameCore::Definition::PolicyModifier &);
    // No separate body
    PolicyModifier(GameCore::Definition::PolicyModifier &&);
    // No separate body
    GameCore::Definition::PolicyModifier & operator=(const GameCore::Definition::PolicyModifier &);
    // No separate body
    GameCore::Definition::PolicyModifier & operator=(GameCore::Definition::PolicyModifier &&);
    // XP2 declaration 0x229a7e0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2241c10
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f0b30
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetModifierId() const;
    // XP2 declaration 0x2205730
    void SetModifierId(const char * modifierId);
    // No separate body
    const char * GetPolicyType() const;
    // XP2 declaration 0x2205750
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x231d520
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ModifierId;  // offset 0x18
    String::Basic m_PolicyType;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PolicyModifierCollectionBuilder
namespace GameCore::Definition {
class PolicyModifierCollectionBuilder {
public:
    // XP2 declaration 0x2205770
    static GameCore::Definition::PolicyModifier * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205810
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205820
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
