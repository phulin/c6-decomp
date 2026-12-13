#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::Factory
namespace GameCore::AI::BehaviorTree {
class Factory : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x26e0220
    static const GameCore::AI::BehaviorTree::Factory & Get();
    // XP2 declaration 0x26e0240
    static GameCore::AI::BehaviorTree::Factory & Edit();
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
public:
    // XP2 declaration 0x26e0260
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x26e02e0
    static GameCore::AI::BehaviorTree::Factory * CreateComponent();
    // XP2 declaration 0x26e0350
    Factory();
    // XP2 declaration 0x26e03b0
    // XP2 declaration 0x26e0430
    virtual ~Factory();  // virtual slot 0
    // XP2 declaration 0x26e0450
    virtual void Initialize(GameCore::Game::IInstance * pkParent);  // virtual slot 2
    // XP2 declaration 0x26e0d00
    virtual void Uninitialize();  // virtual slot 3
    // XP2 declaration 0x26e0d10
    virtual void Reset();  // virtual slot 4
    // XP2 declaration 0x26e0de0
    void CopyBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree & newTree, const String::Basic & treeName, const String::Basic & ownerName, GameCore::AI::BehaviorTree::Manager & newTreeManager) const;
private:
    // XP2 declaration 0x26e0750
    void CreateBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree & tree, const String::Basic & treeName, const String::Basic & ownerName, const String::Basic & parentTreeName, GameCore::AI::BehaviorTree::Manager & treeManager, const char * parentTag, const char * dataTag);
    // XP2 declaration 0x26e19a0
    void InitializeData(GameCore::AI::BehaviorTree::Factory::FactoryNodeData & data, GameCore::AI::BehaviorTree::NodeDefinition & definition, GameCore::AI::BehaviorTree::Blackboard & blackboard, const char * dataTag);
    struct FactoryNodeDefinition;
    struct FactoryNodeData;
    GameCore::AI::BehaviorTree::BehaviorTree * m_protoypeBehaviorTrees;  // offset 0x18
    GameCore::AI::BehaviorTree::Manager m_prototypeManager;  // offset 0x20
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_treeCountQuery;  // offset 0x3c0
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_treeNodesQuery;  // offset 0x3c8
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_treeNodeDataQuery;  // offset 0x3d0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::Factory::FactoryNodeData
namespace GameCore::AI::BehaviorTree {
struct Factory::FactoryNodeData {
public:
    // XP2 declaration 0x26e2d80
    ~FactoryNodeData();
    // XP2 declaration 0x26e1fe0
    FactoryNodeData(Database::IDatabaseQuery1 * pBaseQuery);
    int Index;  // offset 0x0
    int Type;  // offset 0x4
    String::Basic Tag;  // offset 0x8
    String::Basic Default;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::Factory::FactoryNodeDefinition
namespace GameCore::AI::BehaviorTree {
struct Factory::FactoryNodeDefinition {
public:
    // XP2 declaration 0x26e1f50
    FactoryNodeDefinition(Database::IDatabaseQuery1 * pBaseQuery);
    int NodeId;  // offset 0x0
    int NodeJump;  // offset 0x4
    int NodeType;  // offset 0x8
    int NodeShape;  // offset 0xc
    const char * TreeName;  // offset 0x10
};
}
#endif // XP2 scaffold
