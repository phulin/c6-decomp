#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BarbarianManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "au/GameCore/AI/BehaviorTree/BarbarianSpawnRateNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b3020
ACTION_STATE BarbarianSpawnRateNode::Update(NodeData& data, const Player::Instance&, BehaviorTree&) {
    if (data.BarbarianSpawn.TribeNumber.Get()) return ACTION_STATE::BT_SUCCESS;
    return ACTION_STATE::BT_ERROR;
}

// Linux XP2 RVA 0x26b30c0
void BarbarianSpawnRateNode::Execute(NodeData& data, BehaviorTree& tree, Manager&, Player::Instance&) {
    const auto& myData = data.BarbarianSpawn;
    int rate = myData.NewRate.Get() ? *myData.NewRate.Get() : -1;
    auto& barbarians = GameCore::Barbarian::Manager::Edit();
    if (rate >= 0) {
        if (const auto* attackForceDef = barbarians.GetAttackForceForTribe(
                *myData.TribeNumber.Get(), tree.GetTrigger().Handicap, (myData.RaidingForce.Get() && *myData.RaidingForce.Get())))
            rate = attackForceDef->GetSpawnRate();
    }
    barbarians.ChangeSpawnRate(*myData.TribeNumber.Get(), rate);
}

} // namespace GameCore::AI::BehaviorTree
