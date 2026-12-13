#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::SettlementPreference
namespace GameCore::Definition {
class SettlementPreference : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226e4c0
    SettlementPreference();
    // XP2 declaration 0x2280400
    // XP2 declaration 0x2280430
    virtual ~SettlementPreference();  // virtual slot 0
    // No separate body
    SettlementPreference(const GameCore::Definition::SettlementPreference &);
    // No separate body
    SettlementPreference(GameCore::Definition::SettlementPreference &&);
    // No separate body
    GameCore::Definition::SettlementPreference & operator=(const GameCore::Definition::SettlementPreference &);
    // No separate body
    GameCore::Definition::SettlementPreference & operator=(GameCore::Definition::SettlementPreference &&);
    // XP2 declaration 0x210a4a0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226e500
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x210a490
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2304ca0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x23051c0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e400
    const char * GetTypeName() const;
    // No separate body
    const char * GetPreferenceType() const;
    // No separate body
    uint32 GetPreferenceTypeHash() const;
    // XP2 declaration 0x2217ac0
    void SetPreferenceType(const char * preferenceType);
    // XP2 declaration 0x231e3d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_PreferenceTypeHash;  // offset 0x18
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PreferenceType;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::SettlementPreferenceCollectionBuilder
namespace GameCore::Definition {
class SettlementPreferenceCollectionBuilder {
public:
    // XP2 declaration 0x2217b40
    static GameCore::Definition::SettlementPreference * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217be0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217bf0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
