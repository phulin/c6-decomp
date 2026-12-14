#include "xp2/GameCore/AI/BehaviorTree/LockUnitsNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26dd900
GameCore::AI::BehaviorTree::ACTION_STATE LockUnitsNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26dd900: push   rbp
    0x26dd901: push   r15
    0x26dd903: push   r14
    0x26dd905: push   r12
    0x26dd907: push   rbx
    0x26dd908: mov    rbx,r8
    0x26dd90b: mov    r14,rcx
    0x26dd90e: mov    rbp,rdi
    0x26dd911: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26dd916: test   rax,rax
    0x26dd919: je     26dd928
    0x26dd91b: mov    rdi,rbp
    0x26dd91e: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26dd923: cmp    BYTE PTR [rax],0x0
    0x26dd926: je     26dd92c
    0x26dd928: xor    esi,esi
    0x26dd92a: jmp    26dd931
    0x26dd92c: mov    esi,0x1
    0x26dd931: mov    rdi,rbx
    0x26dd934: call   1f8ee90 <GameCore::AI::BehaviorTree::BehaviorTree::SetAllowRecruiting(bool)@plt>
    0x26dd939: add    rbp,0x10
    0x26dd93d: mov    rdi,rbp
    0x26dd940: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26dd945: mov    r15d,0x1
    0x26dd94b: test   rax,rax
    0x26dd94e: je     26dd9b3
    0x26dd950: mov    rdi,rbp
    0x26dd953: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26dd958: cmp    BYTE PTR [rax],0x0
    0x26dd95b: je     26dd9b3
    0x26dd95d: mov    rdi,rbx
    0x26dd960: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26dd965: mov    rbx,rax
    0x26dd968: test   rbx,rbx
    0x26dd96b: je     26dd9ad
    0x26dd96d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26dd972: mov    rdi,rax
    0x26dd975: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x26dd97a: lea    r12,[rax+0x1080]
    0x26dd981: mov    rdi,rbx
    0x26dd984: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26dd989: mov    ebp,eax
    0x26dd98b: mov    rdi,rbx
    0x26dd98e: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26dd993: mov    rdi,rax
    0x26dd996: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26dd99b: mov    rdi,r12
    0x26dd99e: mov    rsi,r14
    0x26dd9a1: mov    edx,ebp
    0x26dd9a3: mov    rcx,rax
    0x26dd9a6: call   1f72450 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const&, GameCore::PlayerTypes, char const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const&, GameCore::PlayerTypes, char const*)@plt>
    0x26dd9ab: jmp    26dd9b3
    0x26dd9ad: mov    r15d,0x4
    0x26dd9b3: mov    eax,r15d
    0x26dd9b6: pop    rbx
    0x26dd9b7: pop    r12
    0x26dd9b9: pop    r14
    0x26dd9bb: pop    r15
    0x26dd9bd: pop    rbp
    0x26dd9be: ret
    */
    xp2::unimplemented(0x26dd900);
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

} // namespace xp2::GameCore::AI::BehaviorTree
