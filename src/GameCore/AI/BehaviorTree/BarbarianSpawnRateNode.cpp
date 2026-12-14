#include "GameCore/AI/BehaviorTree/BarbarianSpawnRateNode.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Barbarian/Manager.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b3020
ACTION_STATE BarbarianSpawnRateNode::Update(NodeData& data, const Player::Instance&, BehaviorTree&) {
    return data.get<BarbarianSpawnRateData>().TribeNumber.Get()
        ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_ERROR;
}

// XP2 pending 0x26b3040
const char * BarbarianSpawnRateNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26b3040: push   rbp
    0x26b3041: push   r15
    0x26b3043: push   r14
    0x26b3045: push   r12
    0x26b3047: push   rbx
    0x26b3048: mov    r14,rcx
    0x26b304b: mov    rbp,rdi
    0x26b304e: lea    rbx,[rbp+0x10]
    0x26b3052: mov    rdi,rbx
    0x26b3055: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b305a: mov    r15d,0xffffffff
    0x26b3060: mov    r12d,0xffffffff
    0x26b3066: test   rax,rax
    0x26b3069: je     26b3076
    0x26b306b: mov    rdi,rbx
    0x26b306e: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b3073: mov    r12d,DWORD PTR [rax]
    0x26b3076: mov    rdi,rbp
    0x26b3079: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b307e: test   rax,rax
    0x26b3081: je     26b308e
    0x26b3083: mov    rdi,rbp
    0x26b3086: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b308b: mov    r15d,DWORD PTR [rax]
    0x26b308e: lea    rsi,[rip+0x850c35]        # 2f03cca <typeinfo name for GameCore::Unit::IManager+0x7a>
    0x26b3095: xor    eax,eax
    0x26b3097: mov    rdi,r14
    0x26b309a: mov    edx,r15d
    0x26b309d: mov    ecx,r12d
    0x26b30a0: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26b30a5: mov    rdi,r14
    0x26b30a8: pop    rbx
    0x26b30a9: pop    r12
    0x26b30ab: pop    r14
    0x26b30ad: pop    r15
    0x26b30af: pop    rbp
    0x26b30b0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26b3040);
}

// Linux XP2 RVA 0x26b30c0
void BarbarianSpawnRateNode::Execute(NodeData& data, BehaviorTree& tree, Manager&, Player::Instance&) {
    const auto& spawn = data.get<BarbarianSpawnRateData>();
    const int tribe = *spawn.TribeNumber.Get();
    int rate = spawn.NewRate.Get() ? *spawn.NewRate.Get() : -1;
    auto& manager = *tree.manager().barbarians;
    if (rate >= 0) {
        const bool raid = spawn.RaidingForce.Get() && *spawn.RaidingForce.Get();
        if (auto* force = manager.GetAttackForceForTribe(tribe, tree.GetTrigger().Handicap, raid))
            rate = force->GetSpawnRate();
    }
    manager.ChangeSpawnRate(tribe, rate);
}

} // namespace GameCore::AI::BehaviorTree
