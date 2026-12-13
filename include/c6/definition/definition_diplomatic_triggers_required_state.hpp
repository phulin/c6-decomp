#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTriggers_RequiredState
namespace GameCore::Definition {
class DiplomaticTriggers_RequiredState : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x222da20
    DiplomaticTriggers_RequiredState();
    // XP2 declaration 0x227aa90
    // XP2 declaration 0x227aac0
    virtual ~DiplomaticTriggers_RequiredState();  // virtual slot 0
    // No separate body
    DiplomaticTriggers_RequiredState(const GameCore::Definition::DiplomaticTriggers_RequiredState &);
    // No separate body
    DiplomaticTriggers_RequiredState(GameCore::Definition::DiplomaticTriggers_RequiredState &&);
    // No separate body
    GameCore::Definition::DiplomaticTriggers_RequiredState & operator=(const GameCore::Definition::DiplomaticTriggers_RequiredState &);
    // No separate body
    GameCore::Definition::DiplomaticTriggers_RequiredState & operator=(GameCore::Definition::DiplomaticTriggers_RequiredState &&);
    // XP2 declaration 0x228cc10
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222da80
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c0ff0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetRequiredState() const;
    // XP2 declaration 0x21f3eb0
    void SetRequiredState(const char * requiredState);
    // No separate body
    const char * GetTriggerType() const;
    // XP2 declaration 0x21f3ed0
    void SetTriggerType(const char * triggerType);
    // No separate body
    const GameCore::Definition::DiplomaticState * GetStateReference() const;
    // XP2 declaration 0x228cc30
    void SetStateReference(const GameCore::Definition::DiplomaticState * stateReference);
    // XP2 declaration 0x231b960
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_RequiredState;  // offset 0x18
    String::Basic m_TriggerType;  // offset 0x20
    const GameCore::Definition::DiplomaticState * m_StateReference;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTriggers_RequiredStateCollectionBuilder
namespace GameCore::Definition {
class DiplomaticTriggers_RequiredStateCollectionBuilder {
public:
    // XP2 declaration 0x21f3ef0
    static GameCore::Definition::DiplomaticTriggers_RequiredState * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3f90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3fa0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cbe0
    static const char * GetPropertySql();
    // XP2 declaration 0x228cc20
    static void AssignProperty(GameCore::Definition::DiplomaticTriggers_RequiredState * diplomaticTriggers_RequiredState, const GameCore::Definition::DiplomaticState * stateReference);
};
}
#endif // XP2 scaffold
