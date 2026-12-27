#include "GameCore/AI/BehaviorTree/BarbarianSpawnRateNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "au/GameCore/AI/BehaviorTree/BarbarianSpawnRateNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b3020
ACTION_STATE BarbarianSpawnRateNode::Update(NodeData& data, const Player::Instance&, BehaviorTree&) {
    return data.BarbarianSpawn.TribeNumber.Get()
        ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_ERROR;
}

// Linux XP2 RVA 0x26b30c0
void BarbarianSpawnRateNode::Execute(NodeData& data, BehaviorTree& tree, Manager&, Player::Instance&) {
    const auto& myData = data.BarbarianSpawn;
    int rate = myData.NewRate.Get() ? *myData.NewRate.Get() : -1;
    auto& barbarians = GameCore::Barbarian::Manager::Edit();
    if (rate >= 0) {
        const int tribe = *myData.TribeNumber.Get();
        const auto handicap = tree.GetTrigger().Handicap;
        const bool raid = myData.RaidingForce.Get() && *myData.RaidingForce.Get();
        if (const auto* attackForceDef = barbarians.GetAttackForceForTribe(
                tribe, handicap, raid))
            rate = attackForceDef->GetSpawnRate();
    }
    barbarians.ChangeSpawnRate(*myData.TribeNumber.Get(), rate);
}

} // namespace GameCore::AI::BehaviorTree
