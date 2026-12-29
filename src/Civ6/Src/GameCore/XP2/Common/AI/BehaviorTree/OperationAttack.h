#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI::BehaviorTree { class BehaviorTree; }
namespace GameCore::AI::BehaviorTree { class Manager; }
namespace GameCore::AI::BehaviorTree { union NodeData; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::AI::BehaviorTree {

class OperationAttackUnits {
public:
    // XP2 declaration 0x26f11b0
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26f12f0
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, ::String::Basic & output);
    // XP2 declaration 0x26f1300
    static void Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player);
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree { class BehaviorTree; }
namespace GameCore::AI::BehaviorTree { class Manager; }
namespace GameCore::AI::BehaviorTree { union NodeData; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI::BehaviorTree {

class OperationAttackTarget {
public:
    // XP2 declaration 0x26f2060
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26f2100
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, ::String::Basic & output);
    // XP2 declaration 0x26f2110
    static void Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player);
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree { class BehaviorTree; }
namespace GameCore::AI::BehaviorTree { class Manager; }
namespace GameCore::AI::BehaviorTree { union NodeData; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI::BehaviorTree {

class OperationProtectUnits {
public:
    // XP2 declaration 0x26f2f30
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26f3130
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, ::String::Basic & output);
    // XP2 declaration 0x26f3140
    static void Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player);
};

} // namespace GameCore::AI::BehaviorTree
