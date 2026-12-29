#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI::BehaviorTree { class BehaviorTree; }
namespace GameCore::AI::BehaviorTree { class Manager; }
namespace GameCore::AI::BehaviorTree { union NodeData; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::AI::BehaviorTree {

class SpyMoveToCityNode {
public:
    // XP2 declaration 0x2703440
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x2703860
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, ::String::Basic & output);
    // XP2 declaration 0x27038d0
    static void Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player);
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree { class BehaviorTree; }
namespace GameCore::AI::BehaviorTree { class Manager; }
namespace GameCore::AI::BehaviorTree { union NodeData; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI::BehaviorTree {

class SpyDoOperationNode {
public:
    // XP2 declaration 0x2703e30
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x2704240
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, ::String::Basic & output);
    // XP2 declaration 0x27042a0
    static void Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player);
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree { class BehaviorTree; }
namespace GameCore::AI::BehaviorTree { union NodeData; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI::BehaviorTree {

class SpyChooseMissionNode {
public:
    // XP2 declaration 0x2704610
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x2704880
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, ::String::Basic & output);
};

} // namespace GameCore::AI::BehaviorTree
