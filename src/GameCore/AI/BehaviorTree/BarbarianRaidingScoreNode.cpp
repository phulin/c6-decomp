#include "GameCore/AI/BehaviorTree/BarbarianRaidingScoreNode.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"

namespace GameCore::AI::BehaviorTree {
using enum ACTION_STATE;

// Linux XP2 RVA 0x26b2e20
ACTION_STATE BarbarianRaidingScoreNode::Update(NodeData & data, ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    auto& raid = data.get<BarbarianRaidingScoreData>();
    if (!raid.TribeNumber.Get() || !raid.NeededScore.Get()) return BT_ERROR;
    const auto* signal = raid.SignalAtStart.Get();
    if (signal && *signal && !raid.HasSignaled && currentTree.GetTrigger().City) {
        // No write to HasSignaled in this entry point.
        owner.game->GetSignals().barbarian_attack_at_city.Emit(*raid.TribeNumber.Get(), currentTree.GetTrigger().City);
    }
    const int score = currentTree.manager().barbarians->GetRaidScoreForTribe(*raid.TribeNumber.Get());
    return score < *raid.NeededScore.Get() ? BT_FAILURE : BT_SUCCESS;
}

// XP2 pending 0x26b2f70
const char * BarbarianRaidingScoreNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26b2f70: push   rbp
    0x26b2f71: push   r15
    0x26b2f73: push   r14
    0x26b2f75: push   r12
    0x26b2f77: push   rbx
    0x26b2f78: mov    r14,rcx
    0x26b2f7b: mov    rbx,rdi
    0x26b2f7e: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x26b2f83: mov    rbp,rax
    0x26b2f86: mov    rdi,rbx
    0x26b2f89: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2f8e: mov    r15d,0xffffffff
    0x26b2f94: mov    r12d,0xffffffff
    0x26b2f9a: test   rax,rax
    0x26b2f9d: je     26b2fb4
    0x26b2f9f: mov    rdi,rbx
    0x26b2fa2: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2fa7: mov    esi,DWORD PTR [rax]
    0x26b2fa9: mov    rdi,rbp
    0x26b2fac: call   1e51630 <GameCore::Barbarian::Manager::GetRaidScoreForTribe(int) const@plt>
    0x26b2fb1: mov    r12d,eax
    0x26b2fb4: mov    rdi,rbx
    0x26b2fb7: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2fbc: test   rax,rax
    0x26b2fbf: je     26b2fcc
    0x26b2fc1: mov    rdi,rbx
    0x26b2fc4: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2fc9: mov    r15d,DWORD PTR [rax]
    0x26b2fcc: add    rbx,0x10
    0x26b2fd0: mov    rdi,rbx
    0x26b2fd3: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2fd8: test   rax,rax
    0x26b2fdb: je     26b2fea
    0x26b2fdd: mov    rdi,rbx
    0x26b2fe0: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2fe5: mov    r8d,DWORD PTR [rax]
    0x26b2fe8: jmp    26b2ff0
    0x26b2fea: mov    r8d,0xffffffff
    0x26b2ff0: lea    rsi,[rip+0x850cba]        # 2f03cb1 <typeinfo name for GameCore::Unit::IManager+0x61>
    0x26b2ff7: xor    eax,eax
    0x26b2ff9: mov    rdi,r14
    0x26b2ffc: mov    edx,r15d
    0x26b2fff: mov    ecx,r12d
    0x26b3002: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26b3007: mov    rdi,r14
    0x26b300a: pop    rbx
    0x26b300b: pop    r12
    0x26b300d: pop    r14
    0x26b300f: pop    r15
    0x26b3011: pop    rbp
    0x26b3012: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26b2f70);
}

} // namespace GameCore::AI::BehaviorTree
