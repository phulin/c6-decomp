#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::BehaviorTree
namespace GameCore::Definition {
class BehaviorTree : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2222d90
    BehaviorTree();
    // XP2 declaration 0x2278b40
    // XP2 declaration 0x2278b70
    virtual ~BehaviorTree();  // virtual slot 0
    // No separate body
    BehaviorTree(const GameCore::Definition::BehaviorTree &);
    // No separate body
    BehaviorTree(GameCore::Definition::BehaviorTree &&);
    // No separate body
    GameCore::Definition::BehaviorTree & operator=(const GameCore::Definition::BehaviorTree &);
    // No separate body
    GameCore::Definition::BehaviorTree & operator=(GameCore::Definition::BehaviorTree &&);
    // XP2 declaration 0x2283d30
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2222de0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x26e22a0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ae560
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x26e22b0
    const char * GetTreeName() const;
    // XP2 declaration 0x26e38f0
    uint32 GetTreeNameHash() const;
    // XP2 declaration 0x21eaef0
    void SetTreeName(const char * treeName);
    // No separate body
    const GameCore::Definition::TriggeredBehaviorTreeReferenceCollection & GetTriggerCollection() const;
    // XP2 declaration 0x2283fb0
    void SetTriggerCollection(GameCore::Definition::TriggeredBehaviorTreeReferenceCollection && triggerCollection);
    // XP2 declaration 0x231ae60
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_TreeNameHash;  // offset 0x18
    String::Basic m_TreeName;  // offset 0x20
    GameCore::Definition::TriggeredBehaviorTreeReferenceCollection m_TriggerCollection;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BehaviorTreeCollectionBuilder
namespace GameCore::Definition {
class BehaviorTreeCollectionBuilder {
public:
    // XP2 declaration 0x21eaf30
    static GameCore::Definition::BehaviorTree * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eafb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eafc0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BehaviorTreeTriggerCollectionPropertyBuilder
namespace GameCore::Definition {
class BehaviorTreeTriggerCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BehaviorTreeTriggerCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree> > {
public:
    // XP2 declaration 0x2283d00
    static const char * GetPropertySql();
    // XP2 declaration 0x2283d70
    static void AssignProperty(GameCore::Definition::BehaviorTree * behaviorTree, GameCore::Definition::TriggeredBehaviorTreeReferenceCollection && triggerCollection);
};
}
#endif // XP2 scaffold
