#pragma once

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Game/Component/IInstance.hpp"

#include <memory>
#include <vector>

namespace GameCore::AI::BehaviorTree {

class Factory : public GameCore::Game::Component::IInstance {
public:
    // Bind resolved prototypes in collection-index order for focused simulator fixtures.
    Manager& prototypeManager();
    NODE_TYPE nodeType(int collectionIndex) const;
    int definitionIndex(NODE_TYPE type) const;
    std::span<BehaviorTree> configure(const Definition::BehaviorTreeCollection& rows);
    struct FactoryNodeData;
    struct FactoryNodeDefinition;
    static const GameCore::AI::BehaviorTree::Factory & Get();
    static GameCore::AI::BehaviorTree::Factory & Edit();
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    static GameCore::AI::BehaviorTree::Factory * CreateComponent();
    Factory();
    ~Factory() override;
    void Initialize() override;
    void Initialize(GameCore::Game::IInstance* parent) override;
private:
    friend void InitializeBehaviorTreeNodeIndices();
    const std::vector<NODE_TYPE>& indices() const;
    std::vector<NODE_TYPE> detachedIndices;
    void loadPrototypes();
    void CreateBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree & tree, const String::Basic & treeName, const String::Basic & ownerName, const String::Basic & parentTreeName, GameCore::AI::BehaviorTree::Manager & treeManager, const char * parentTag, const char * dataTag);
public:
    void Uninitialize() override;
    virtual void Reset();
    void CopyBehaviorTree(BehaviorTree& newTree, const String::Basic& treeName,
                               const String::Basic& ownerName, Manager& newTreeManager) const;
private:
    // DWARF: void InitializeData(GameCore::AI::BehaviorTree::Factory::FactoryNodeData & data, GameCore::AI::BehaviorTree::NodeDefinition & definition, GameCore::AI::BehaviorTree::Blackboard & blackboard, const char * dataTag);
    void InitializeData(GameCore::AI::BehaviorTree::Factory::FactoryNodeData & data, GameCore::AI::BehaviorTree::NodeDefinition & definition, GameCore::AI::BehaviorTree::Blackboard & blackboard, const char * dataTag);
    const Definition::BehaviorTreeCollection* definitions{};
    Manager m_prototypeManager;  // 0x20
    // Destroy the array before the manager that owns its shared data.
    std::unique_ptr<BehaviorTree[]> m_protoypeBehaviorTrees;  // 0x18
    std::unique_ptr<Database::IDatabaseQuery1> m_treeCountQuery;  // 0x3c0
    std::unique_ptr<Database::IDatabaseQuery1> m_treeNodesQuery;  // 0x3c8
    std::unique_ptr<Database::IDatabaseQuery1> m_treeNodeDataQuery;  // 0x3d0
};

struct Factory::FactoryNodeData {
    FactoryNodeData(Database::IDatabaseQuery1 * pBaseQuery);
    ~FactoryNodeData();
    int Index;  // 0x0
    int Type;  // 0x4
    String::Basic Tag;  // 0x8
    String::Basic Default;  // 0x10
};

struct Factory::FactoryNodeDefinition {
    FactoryNodeDefinition(Database::IDatabaseQuery1 * pBaseQuery);
    int NodeId;  // 0x0
    int NodeJump;  // 0x4
    int NodeType;  // 0x8
    int NodeShape;  // 0xc
    const char * TreeName;  // 0x10
};

} // namespace GameCore::AI::BehaviorTree
