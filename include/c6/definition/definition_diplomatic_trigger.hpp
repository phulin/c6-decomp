#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTrigger
namespace GameCore::Definition {
class DiplomaticTrigger : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x222d3f0
    DiplomaticTrigger();
    // XP2 declaration 0x227a9e0
    // XP2 declaration 0x227aa10
    virtual ~DiplomaticTrigger();  // virtual slot 0
    // No separate body
    DiplomaticTrigger(const GameCore::Definition::DiplomaticTrigger &);
    // No separate body
    DiplomaticTrigger(GameCore::Definition::DiplomaticTrigger &&);
    // No separate body
    GameCore::Definition::DiplomaticTrigger & operator=(const GameCore::Definition::DiplomaticTrigger &);
    // No separate body
    GameCore::Definition::DiplomaticTrigger & operator=(GameCore::Definition::DiplomaticTrigger &&);
    // XP2 declaration 0x228ca70
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222d440
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2096d50
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c04f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22c0a10
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b940
    const char * GetTypeName() const;
    // No separate body
    const char * GetTriggerType() const;
    // No separate body
    uint32 GetTriggerTypeHash() const;
    // XP2 declaration 0x21f3c00
    void SetTriggerType(const char * triggerType);
    // XP2 declaration 0x2097240
    const GameCore::Definition::DiplomaticStateReferenceCollection & GetRequiredStateCollection() const;
    // XP2 declaration 0x228ca90
    void SetRequiredStateCollection(GameCore::Definition::DiplomaticStateReferenceCollection && requiredStateCollection);
    // XP2 declaration 0x231b910
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_TriggerTypeHash;  // offset 0x18
    String::Basic m_TriggerType;  // offset 0x20
    GameCore::Definition::DiplomaticStateReferenceCollection m_RequiredStateCollection;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTriggerCollectionBuilder
namespace GameCore::Definition {
class DiplomaticTriggerCollectionBuilder {
public:
    // XP2 declaration 0x21f3c40
    static GameCore::Definition::DiplomaticTrigger * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3cc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3cd0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTriggerRequiredStateCollectionPropertyBuilder
namespace GameCore::Definition {
class DiplomaticTriggerRequiredStateCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticTriggerRequiredStateCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState> > {
public:
    // XP2 declaration 0x228ca40
    static const char * GetPropertySql();
    // XP2 declaration 0x228ca80
    static void AssignProperty(GameCore::Definition::DiplomaticTrigger * diplomaticTrigger, GameCore::Definition::DiplomaticStateReferenceCollection && requiredStateCollection);
};
}
#endif // XP2 scaffold
