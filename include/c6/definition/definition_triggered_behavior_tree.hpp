#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::TriggeredBehaviorTree
namespace GameCore::Definition {
class TriggeredBehaviorTree : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2272bb0
    TriggeredBehaviorTree();
    // XP2 declaration 0x2280fc0
    // XP2 declaration 0x2281000
    virtual ~TriggeredBehaviorTree();  // virtual slot 0
    // No separate body
    TriggeredBehaviorTree(const GameCore::Definition::TriggeredBehaviorTree &);
    // No separate body
    TriggeredBehaviorTree(GameCore::Definition::TriggeredBehaviorTree &&);
    // No separate body
    GameCore::Definition::TriggeredBehaviorTree & operator=(const GameCore::Definition::TriggeredBehaviorTree &);
    // No separate body
    GameCore::Definition::TriggeredBehaviorTree & operator=(GameCore::Definition::TriggeredBehaviorTree &&);
    // XP2 declaration 0x2112160
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2272c40
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230d320
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x230d850
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231eb20
    const char * GetTypeName() const;
    // No separate body
    const char * GetAIEvent() const;
    // No separate body
    uint32 GetAIEventHash() const;
    // XP2 declaration 0x221a4a0
    void SetAIEvent(const char * aIEvent);
    // XP2 declaration 0x21124c0
    const char * GetOperationName() const;
    // XP2 declaration 0x221a4e0
    void SetOperationName(const char * operationName);
    // XP2 declaration 0x21124f0
    int32 GetPriority() const;
    // XP2 declaration 0x2272c50
    void SetPriority(int32 priority);
    // XP2 declaration 0x21124b0
    const char * GetTreeName() const;
    // XP2 declaration 0x221a540
    void SetTreeName(const char * treeName);
    // No separate body
    const char * GetTriggerType() const;
    // No separate body
    uint32 GetTriggerTypeHash() const;
    // XP2 declaration 0x221a560
    void SetTriggerType(const char * triggerType);
    // XP2 declaration 0x2112140
    const GameCore::Definition::AiEvent * GetEventReference() const;
    // XP2 declaration 0x2323700
    void SetEventReference(const GameCore::Definition::AiEvent * eventReference);
    // No separate body
    const GameCore::Definition::BehaviorTree * GetTreeReference() const;
    // XP2 declaration 0x2323780
    void SetTreeReference(const GameCore::Definition::BehaviorTree * treeReference);
    // XP2 declaration 0x231eaf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_AIEventHash;  // offset 0x18
    uint32 m_TriggerTypeHash;  // offset 0x1c
    int32 m_Priority;  // offset 0x20
    String::Basic m_AIEvent;  // offset 0x28
    String::Basic m_TreeName;  // offset 0x30
    String::Basic m_TriggerType;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_OperationName;  // offset 0x40
    const GameCore::Definition::AiEvent * m_EventReference;  // offset 0x50
    const GameCore::Definition::BehaviorTree * m_TreeReference;  // offset 0x58
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TriggeredBehaviorTreeCollectionBuilder
namespace GameCore::Definition {
class TriggeredBehaviorTreeCollectionBuilder {
public:
    // XP2 declaration 0x221a5a0
    static GameCore::Definition::TriggeredBehaviorTree * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221a6c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221a6d0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TriggeredBehaviorTreeEventReferencePropertyBuilder
namespace GameCore::Definition {
class TriggeredBehaviorTreeEventReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TriggeredBehaviorTreeEventReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2323680
    static const char * GetPropertySql();
    // XP2 declaration 0x23236e0
    static void AssignProperty(GameCore::Definition::TriggeredBehaviorTree * triggeredBehaviorTree, const GameCore::Definition::AiEvent * eventReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TriggeredBehaviorTreeTreeReferencePropertyBuilder
namespace GameCore::Definition {
class TriggeredBehaviorTreeTreeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TriggeredBehaviorTreeTreeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2323710
    static const char * GetPropertySql();
    // XP2 declaration 0x2323770
    static void AssignProperty(GameCore::Definition::TriggeredBehaviorTree * triggeredBehaviorTree, const GameCore::Definition::BehaviorTree * treeReference);
};
}
#endif // XP2 scaffold
