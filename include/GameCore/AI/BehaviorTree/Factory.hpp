#pragma once

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Game/Component/IInstance.hpp"

#include <memory>

namespace GameCore::AI::BehaviorTree {

class Factory : public GameCore::Game::Component::IInstance {
public:
    // Bind resolved prototypes in collection-index order until database loading lands.
    Manager& prototypeManager() { return m_prototypeManager; }
    std::span<BehaviorTree> configure(const Definition::BehaviorTreeCollection& rows);
    class FactoryNodeData;
    class FactoryNodeDefinition;
    // XP2 declaration 0x26e0220
    static const GameCore::AI::BehaviorTree::Factory & Get();
    // XP2 declaration 0x26e0240
    static GameCore::AI::BehaviorTree::Factory & Edit();
    // XP2 declaration 0x26e0260
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x26e02e0
    static GameCore::AI::BehaviorTree::Factory * CreateComponent();
    Factory();
    ~Factory() override;
    // XP2 declaration 0x26e0450
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
private:
    // XP2 declaration 0x26e0750
    void CreateBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree & tree, const String::Basic & treeName, const String::Basic & ownerName, const String::Basic & parentTreeName, GameCore::AI::BehaviorTree::Manager & treeManager, const char * parentTag, const char * dataTag);
public:
    void Uninitialize() override;
    virtual void Reset();
    void CopyBehaviorTree(BehaviorTree& newTree, const std::string& treeName,
                               const std::string& ownerName, Manager& newTreeManager) const;
private:
    // XP2 declaration 0x26e19a0
    // DWARF: void InitializeData(GameCore::AI::BehaviorTree::Factory::FactoryNodeData & data, GameCore::AI::BehaviorTree::NodeDefinition & definition, GameCore::AI::BehaviorTree::Blackboard & blackboard, const char * dataTag);
    void InitializeData(xp2::Type<"GameCore::AI::BehaviorTree::Factory::FactoryNodeData"> & data, GameCore::AI::BehaviorTree::NodeDefinition & definition, GameCore::AI::BehaviorTree::Blackboard & blackboard, const char * dataTag);
    const Definition::BehaviorTreeCollection* definitions{};
    Manager m_prototypeManager;  // 0x20
    // Destroy the array before the manager that owns its shared data.
    std::unique_ptr<BehaviorTree[]> m_protoypeBehaviorTrees;  // 0x18
    std::unique_ptr<Database::IDatabaseQuery1> m_treeCountQuery;  // 0x3c0
    std::unique_ptr<Database::IDatabaseQuery1> m_treeNodesQuery;  // 0x3c8
    std::unique_ptr<Database::IDatabaseQuery1> m_treeNodeDataQuery;  // 0x3d0
};

class Factory::FactoryNodeData {
public:
    // XP2 declaration 0x26e1fe0
    FactoryNodeData(Database::IDatabaseQuery1 * pBaseQuery);
    // XP2 declaration 0x26e2d80
    ~FactoryNodeData();
private:
    int Index;  // 0x0
    int Type;  // 0x4
    String::Basic Tag;  // 0x8
    String::Basic Default;  // 0x10
};

class Factory::FactoryNodeDefinition {
public:
    // XP2 declaration 0x26e1f50
    FactoryNodeDefinition(Database::IDatabaseQuery1 * pBaseQuery);
private:
    int NodeId;  // 0x0
    int NodeJump;  // 0x4
    int NodeType;  // 0x8
    int NodeShape;  // 0xc
    const char * TreeName;  // 0x10
};

} // namespace GameCore::AI::BehaviorTree
