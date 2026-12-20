#include "GameCore/AI/BehaviorTree/OperationChangeTarget.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Player/Instance.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26fe1f0
void OperationChangeTarget::Execute(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &) {
    currentTree.GetOperation();
}

} // namespace GameCore::AI::BehaviorTree
