#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::AI::BehaviorTree { class BehaviorTree; }
namespace GameCore::AI::BehaviorTree { class Blackboard; }
namespace GameCore::AI::BehaviorTree { struct NodeDefinition; }
namespace GameCore::Game { class IInstance; }

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI::BehaviorTree {

class Factory : public GameCore::Game::Component::IInstance {
    struct FactoryNodeDefinition;
    struct FactoryNodeData;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    struct FactoryNodeDefinition {
        int NodeId;
        int NodeJump;
        int NodeType;
        int NodeShape;
        const char * TreeName;
        // XP2 declaration 0x26e1f50
        FactoryNodeDefinition(::Database::IDatabaseQuery1 * pBaseQuery);
    };
    struct FactoryNodeData {
        int Index;
        int Type;
        ::String::Basic Tag;
        ::String::Basic Default;
        // XP2 declaration 0x26e1fe0
        FactoryNodeData(::Database::IDatabaseQuery1 * pBaseQuery);
    };
    GameCore::AI::BehaviorTree::BehaviorTree * m_protoypeBehaviorTrees;
    GameCore::AI::BehaviorTree::Manager m_prototypeManager;
    std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > m_treeCountQuery;
    std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > m_treeNodesQuery;
    std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > m_treeNodeDataQuery;
public:
    // XP2 declaration 0x26e0220
    static const GameCore::AI::BehaviorTree::Factory & Get();
    // XP2 declaration 0x26e0240
    static GameCore::AI::BehaviorTree::Factory & Edit();
    // XP2 declaration 0x26e0260
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x26e02e0
    static GameCore::AI::BehaviorTree::Factory * CreateComponent();
    // XP2 declaration 0x26e0350
    Factory();
    // XP2 declaration 0x26e03b0
    // XP2 declaration 0x26e0430
    virtual ~Factory();
    // XP2 declaration 0x26e0450
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x26e0d00
    virtual void Uninitialize();
    // XP2 declaration 0x26e0d10
    virtual void Reset();
    // XP2 declaration 0x26e0de0
    void CopyBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree & newTree, const ::String::Basic & treeName, const ::String::Basic & ownerName, GameCore::AI::BehaviorTree::Manager & newTreeManager) const;
private:
    // XP2 declaration 0x26e0750
    void CreateBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree & tree, const ::String::Basic & treeName, const ::String::Basic & ownerName, const ::String::Basic & parentTreeName, GameCore::AI::BehaviorTree::Manager & treeManager, const char * parentTag, const char * dataTag);
    // XP2 declaration 0x26e19a0
    void InitializeData(GameCore::AI::BehaviorTree::Factory::FactoryNodeData & data, GameCore::AI::BehaviorTree::NodeDefinition & definition, GameCore::AI::BehaviorTree::Blackboard & blackboard, const char * dataTag);
};

} // namespace GameCore::AI::BehaviorTree
