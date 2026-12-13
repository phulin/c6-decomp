#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::TurnTimer
namespace GameCore::Definition {
class TurnTimer : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2273220
    TurnTimer();
    // XP2 declaration 0x22810e0
    // XP2 declaration 0x2281120
    virtual ~TurnTimer();  // virtual slot 0
    // No separate body
    TurnTimer(const GameCore::Definition::TurnTimer &);
    // No separate body
    TurnTimer(GameCore::Definition::TurnTimer &&);
    // No separate body
    GameCore::Definition::TurnTimer & operator=(const GameCore::Definition::TurnTimer &);
    // No separate body
    GameCore::Definition::TurnTimer & operator=(GameCore::Definition::TurnTimer &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22732a0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230e680
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x230ebb0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ec10
    const char * GetTypeName() const;
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x221aca0
    void SetDescription(const char * description);
    // XP2 declaration 0x2c85530
    const char * GetName() const;
    // XP2 declaration 0x221acc0
    void SetName(const char * name);
    // No separate body
    const char * GetTurnTimerType() const;
    // No separate body
    uint32 GetTurnTimerTypeHash() const;
    // XP2 declaration 0x221ace0
    void SetTurnTimerType(const char * turnTimerType);
    // XP2 declaration 0x231ebe0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_TurnTimerTypeHash;  // offset 0x18
    String::Basic m_Description;  // offset 0x20
    String::Basic m_Name;  // offset 0x28
    String::Basic m_TurnTimerType;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TurnTimerCollectionBuilder
namespace GameCore::Definition {
class TurnTimerCollectionBuilder {
public:
    // XP2 declaration 0x221ad20
    static GameCore::Definition::TurnTimer * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221ade0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221adf0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
