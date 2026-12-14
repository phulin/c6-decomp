#include "xp2/GameCore/AI/BehaviorTree/CancelContractNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26dd7b0
GameCore::AI::BehaviorTree::ACTION_STATE CancelContractNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26dd7b0: push   rax
    0x26dd7b1: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dd7b6: xor    ecx,ecx
    0x26dd7b8: test   rax,rax
    0x26dd7bb: sete   cl
    0x26dd7be: lea    eax,[rcx+rcx*2]
    0x26dd7c1: add    eax,0x1
    0x26dd7c4: pop    rcx
    0x26dd7c5: ret
    */
    xp2::unimplemented(0x26dd7b0);
}

// XP2 pending 0x26dd7d0
const char * CancelContractNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26dd7d0: push   rbp
    0x26dd7d1: push   r15
    0x26dd7d3: push   r14
    0x26dd7d5: push   rbx
    0x26dd7d6: sub    rsp,0x18
    0x26dd7da: mov    r14,rcx
    0x26dd7dd: mov    r15,rdx
    0x26dd7e0: mov    rbx,rdi
    0x26dd7e3: or     esi,0x1
    0x26dd7e6: lea    rbp,[rip+0x71f565]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26dd7ed: cmp    esi,0x5
    0x26dd7f0: je     26dd862
    0x26dd7f2: mov    rdi,rbx
    0x26dd7f5: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26dd7fa: test   rax,rax
    0x26dd7fd: je     26dd862
    0x26dd7ff: mov    rdi,rbx
    0x26dd802: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26dd807: mov    ebp,DWORD PTR [rax]
    0x26dd809: lea    rbx,[rsp+0x8]
    0x26dd80e: mov    rdi,rbx
    0x26dd811: mov    rsi,r15
    0x26dd814: mov    edx,ebp
    0x26dd816: call   1fb6410 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int) const@plt>
    0x26dd81b: xor    esi,esi
    0x26dd81d: mov    rdi,rbx
    0x26dd820: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x26dd825: test   al,al
    0x26dd827: je     26dd83e
    0x26dd829: lea    rsi,[rip+0x82782f]        # 2f0505f <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x19f>
    0x26dd830: xor    eax,eax
    0x26dd832: mov    rdi,r14
    0x26dd835: mov    edx,ebp
    0x26dd837: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dd83c: jmp    26dd84d
    0x26dd83e: lea    rsi,[rip+0x827830]        # 2f05075 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x1b5>
    0x26dd845: mov    rdi,r14
    0x26dd848: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26dd84d: mov    rdi,r14
    0x26dd850: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26dd855: mov    rbp,rax
    0x26dd858: lea    rdi,[rsp+0x8]
    0x26dd85d: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dd862: mov    rax,rbp
    0x26dd865: add    rsp,0x18
    0x26dd869: pop    rbx
    0x26dd86a: pop    r14
    0x26dd86c: pop    r15
    0x26dd86e: pop    rbp
    0x26dd86f: ret
    0x26dd870: mov    rbx,rax
    0x26dd873: lea    rdi,[rsp+0x8]
    0x26dd878: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dd87d: mov    rdi,rbx
    0x26dd880: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26dd7d0);
}

// XP2 pending 0x26dd890
void CancelContractNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26dd890: push   r14
    0x26dd892: push   rbx
    0x26dd893: sub    rsp,0x18
    0x26dd897: mov    rbx,rsi
    0x26dd89a: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26dd89f: mov    edx,DWORD PTR [rax]
    0x26dd8a1: lea    r14,[rsp+0x8]
    0x26dd8a6: mov    rdi,r14
    0x26dd8a9: mov    rsi,rbx
    0x26dd8ac: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26dd8b1: xor    esi,esi
    0x26dd8b3: mov    rdi,r14
    0x26dd8b6: call   1e859f0 <GameCore::AI::Control::Handle::operator!=(GameCore::AI::Control::Contract const*) const@plt>
    0x26dd8bb: test   al,al
    0x26dd8bd: je     26dd8d1
    0x26dd8bf: lea    rdi,[rsp+0x8]
    0x26dd8c4: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26dd8c9: mov    rdi,rax
    0x26dd8cc: call   1e3f170 <GameCore::AI::Control::Contract::CancelContract()@plt>
    0x26dd8d1: lea    rdi,[rsp+0x8]
    0x26dd8d6: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dd8db: add    rsp,0x18
    0x26dd8df: pop    rbx
    0x26dd8e0: pop    r14
    0x26dd8e2: ret
    0x26dd8e3: mov    rbx,rax
    0x26dd8e6: lea    rdi,[rsp+0x8]
    0x26dd8eb: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26dd8f0: mov    rdi,rbx
    0x26dd8f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26dd890);
}

} // namespace xp2::GameCore::AI::BehaviorTree
