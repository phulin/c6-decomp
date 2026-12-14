#include "xp2/GameCore/AI/BehaviorTree/HasPlayerAbilityDecorator.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26da560
unsigned int HasPlayerAbilityDecorator::Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26da560: mov    eax,DWORD PTR [rsi+0x10]
    0x26da563: ret
    */
    xp2::unimplemented(0x26da560);
}

// XP2 pending 0x26da570
GameCore::AI::BehaviorTree::ACTION_STATE HasPlayerAbilityDecorator::Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26da570: push   rbp
    0x26da571: push   r15
    0x26da573: push   r14
    0x26da575: push   r12
    0x26da577: push   rbx
    0x26da578: mov    r15,rdx
    0x26da57b: mov    rbx,rsi
    0x26da57e: mov    r14,rdi
    0x26da581: mov    rdi,rbx
    0x26da584: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26da589: test   rax,rax
    0x26da58c: je     26da5a3
    0x26da58e: mov    rdi,rbx
    0x26da591: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26da596: movzx  eax,BYTE PTR [rax]
    0x26da599: lea    r12d,[rax+rax*1]
    0x26da59d: add    r12d,0x1
    0x26da5a1: jmp    26da5a9
    0x26da5a3: mov    r12d,0x1
    0x26da5a9: mov    BYTE PTR [rbx+0x30],0x0
    0x26da5ad: lea    rbp,[rbx+0x10]
    0x26da5b1: mov    rdi,rbp
    0x26da5b4: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26da5b9: test   rax,rax
    0x26da5bc: je     26da5d7
    0x26da5be: mov    rdi,rbp
    0x26da5c1: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26da5c6: cmp    BYTE PTR [rax],0x0
    0x26da5c9: je     26da5d7
    0x26da5cb: mov    rdi,r15
    0x26da5ce: call   1f7b880 <GameCore::Player::Instance::GetUnitModifiedWonderPercent() const@plt>
    0x26da5d3: test   eax,eax
    0x26da5d5: jle    26da612
    0x26da5d7: lea    rbp,[rbx+0x20]
    0x26da5db: mov    rdi,rbp
    0x26da5de: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26da5e3: test   rax,rax
    0x26da5e6: je     26da601
    0x26da5e8: mov    rdi,rbp
    0x26da5eb: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26da5f0: cmp    BYTE PTR [rax],0x0
    0x26da5f3: je     26da601
    0x26da5f5: mov    rdi,r15
    0x26da5f8: call   1f29b40 <GameCore::Player::Instance::GetUnitModifiedDistrictPercent() const@plt>
    0x26da5fd: test   eax,eax
    0x26da5ff: jle    26da612
    0x26da601: mov    eax,DWORD PTR [r14+0x8]
    0x26da605: mov    DWORD PTR [r14+0x10],eax
    0x26da609: mov    BYTE PTR [rbx+0x30],0x1
    0x26da60d: xor    r12d,r12d
    0x26da610: jmp    26da61a
    0x26da612: mov    eax,DWORD PTR [r14+0x4]
    0x26da616: mov    DWORD PTR [r14+0x10],eax
    0x26da61a: mov    eax,r12d
    0x26da61d: pop    rbx
    0x26da61e: pop    r12
    0x26da620: pop    r14
    0x26da622: pop    r15
    0x26da624: pop    rbp
    0x26da625: ret
    */
    xp2::unimplemented(0x26da570);
}

// XP2 pending 0x26da630
unsigned int HasPlayerAbilityDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26da630: test   esi,esi
    0x26da632: je     26da63b
    0x26da634: mov    DWORD PTR [rdi],esi
    0x26da636: mov    eax,DWORD PTR [r8+0x4]
    0x26da63a: ret
    0x26da63b: xor    eax,eax
    0x26da63d: ret
    */
    xp2::unimplemented(0x26da630);
}

// XP2 pending 0x26da640
const char * HasPlayerAbilityDecorator::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26da640: push   r15
    0x26da642: push   r14
    0x26da644: push   r13
    0x26da646: push   r12
    0x26da648: push   rbx
    0x26da649: mov    r14,rcx
    0x26da64c: mov    r15,rdi
    0x26da64f: lea    rbx,[r15+0x10]
    0x26da653: mov    rdi,rbx
    0x26da656: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26da65b: lea    r13,[rip+0x7225ee]        # 2dfcc50 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x480>
    0x26da662: mov    r12,r13
    0x26da665: test   rax,rax
    0x26da668: je     26da687
    0x26da66a: mov    rdi,rbx
    0x26da66d: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26da672: cmp    BYTE PTR [rax],0x0
    0x26da675: lea    rax,[rip+0x7225d4]        # 2dfcc50 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x480>
    0x26da67c: lea    r12,[rip+0x759a02]        # 2e34085 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2a5>
    0x26da683: cmove  r12,rax
    0x26da687: lea    rbx,[r15+0x20]
    0x26da68b: mov    rdi,rbx
    0x26da68e: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26da693: test   rax,rax
    0x26da696: je     26da6b5
    0x26da698: mov    rdi,rbx
    0x26da69b: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26da6a0: cmp    BYTE PTR [rax],0x0
    0x26da6a3: lea    rax,[rip+0x7225a6]        # 2dfcc50 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x480>
    0x26da6aa: lea    r13,[rip+0x7599d4]        # 2e34085 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2a5>
    0x26da6b1: cmove  r13,rax
    0x26da6b5: cmp    BYTE PTR [r15+0x30],0x0
    0x26da6ba: lea    rax,[rip+0x82a897]        # 2f04f58 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x98>
    0x26da6c1: lea    r8,[rip+0x82a889]        # 2f04f51 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x91>
    0x26da6c8: cmove  r8,rax
    0x26da6cc: lea    rsi,[rip+0x755180]        # 2e2f853 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1c3>
    0x26da6d3: xor    eax,eax
    0x26da6d5: mov    rdi,r14
    0x26da6d8: mov    rdx,r12
    0x26da6db: mov    rcx,r13
    0x26da6de: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26da6e3: mov    rdi,r14
    0x26da6e6: pop    rbx
    0x26da6e7: pop    r12
    0x26da6e9: pop    r13
    0x26da6eb: pop    r14
    0x26da6ed: pop    r15
    0x26da6ef: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26da640);
}

} // namespace xp2::GameCore::AI::BehaviorTree
