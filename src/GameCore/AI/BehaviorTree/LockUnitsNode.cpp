#include "GameCore/AI/BehaviorTree/LockUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26dd900
ACTION_STATE LockUnitsNode::Update(NodeData& data, ACTION_STATE, bool, const Player::Instance& owner, BehaviorTree& currentTree) {
    using enum ACTION_STATE;
    auto& state = data.get<LockUnitsData>();
    const auto* lock = state.Lock.Get();
    currentTree.SetAllowRecruiting(lock && !*lock);
    const auto* signal = state.SendReadySignal.Get();
    if (signal && *signal) {
        const auto* operation = currentTree.GetOperation();
        if (!operation) return BT_ERROR;
        owner.game->GetSignals().ai_begin_military_operation.Emit(
            owner, int(operation->GetEnemyPlayer()), operation->GetOpDef().OpName.c_str());
    }
    return BT_SUCCESS;
}

// XP2 pending 0x26dd9c0
const char * LockUnitsNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26dd9c0: push   r14
    0x26dd9c2: push   rbx
    0x26dd9c3: push   rax
    0x26dd9c4: mov    r14,rcx
    0x26dd9c7: mov    rbx,rdi
    0x26dd9ca: or     esi,0x1
    0x26dd9cd: cmp    esi,0x5
    0x26dd9d0: jne    26dd9e1
    0x26dd9d2: lea    rax,[rip+0x71f379]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26dd9d9: add    rsp,0x8
    0x26dd9dd: pop    rbx
    0x26dd9de: pop    r14
    0x26dd9e0: ret
    0x26dd9e1: mov    rdi,rbx
    0x26dd9e4: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26dd9e9: test   rax,rax
    0x26dd9ec: je     26dd9fb
    0x26dd9ee: mov    rdi,rbx
    0x26dd9f1: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26dd9f6: cmp    BYTE PTR [rax],0x0
    0x26dd9f9: je     26dda0e
    0x26dd9fb: lea    rsi,[rip+0x82767f]        # 2f05081 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x1c1>
    0x26dda02: xor    eax,eax
    0x26dda04: mov    rdi,r14
    0x26dda07: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dda0c: jmp    26dda1d
    0x26dda0e: lea    rsi,[rip+0x827679]        # 2f0508e <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x1ce>
    0x26dda15: mov    rdi,r14
    0x26dda18: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26dda1d: mov    rdi,r14
    0x26dda20: add    rsp,0x8
    0x26dda24: pop    rbx
    0x26dda25: pop    r14
    0x26dda27: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26dd9c0);
}

} // namespace GameCore::AI::BehaviorTree
