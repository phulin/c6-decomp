#include "xp2/GameCore/AI/BehaviorTree/IsNearFalloutNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d6580
GameCore::AI::BehaviorTree::ACTION_STATE IsNearFalloutNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d6580: push   rbp
    0x26d6581: push   r15
    0x26d6583: push   r14
    0x26d6585: push   r13
    0x26d6587: push   r12
    0x26d6589: push   rbx
    0x26d658a: sub    rsp,0x98
    0x26d6591: mov    r14,r8
    0x26d6594: mov    rbx,rcx
    0x26d6597: mov    rbp,rdi
    0x26d659a: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26d659f: test   rax,rax
    0x26d65a2: je     26d65b4
    0x26d65a4: mov    rdi,rbp
    0x26d65a7: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26d65ac: mov    eax,DWORD PTR [rax]
    0x26d65ae: mov    DWORD PTR [rsp+0x24],eax
    0x26d65b2: jmp    26d65bc
    0x26d65b4: mov    DWORD PTR [rsp+0x24],0x1
    0x26d65bc: call   1f055e0 <GameCore::Game::Fallout::Manager::Get()@plt>
    0x26d65c1: mov    QWORD PTR [rsp+0x38],rax
    0x26d65c6: mov    rdi,r14
    0x26d65c9: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26d65ce: mov    r14,rax
    0x26d65d1: test   r14,r14
    0x26d65d4: je     26d66ef
    0x26d65da: mov    BYTE PTR [rsp+0x23],0x0
    0x26d65df: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x26d65e4: mov    QWORD PTR [rsp+0x30],rax
    0x26d65e9: mov    rdi,r14
    0x26d65ec: call   1e63d70 <GameCore::AI::Operation::Operation::begin()@plt>
    0x26d65f1: mov    r13,rax
    0x26d65f4: mov    rdi,r14
    0x26d65f7: call   1ef9660 <GameCore::AI::Operation::Operation::end()@plt>
    0x26d65fc: mov    QWORD PTR [rsp+0x28],rax
    0x26d6601: cmp    r13,rax
    0x26d6604: je     26d66dd
    0x26d660a: nop    WORD PTR [rax+rax*1+0x0]
    0x26d6610: mov    rdi,r13
    0x26d6613: call   1f136a0 <GameCore::AI::Operation::OperationTeam::begin()@plt>
    0x26d6618: mov    r14,rax
    0x26d661b: mov    rdi,r13
    0x26d661e: call   1f16040 <GameCore::AI::Operation::OperationTeam::end()@plt>
    0x26d6623: mov    r15,rax
    0x26d6626: cmp    r14,r15
    0x26d6629: je     26d66cb
    0x26d662f: nop
    0x26d6630: mov    rdi,rbx
    0x26d6633: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d6638: mov    esi,DWORD PTR [r14]
    0x26d663b: mov    rdi,rax
    0x26d663e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d6643: mov    r12,rax
    0x26d6646: test   r12,r12
    0x26d6649: je     26d66be
    0x26d664b: mov    rdi,r12
    0x26d664e: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d6653: test   al,al
    0x26d6655: jne    26d66be
    0x26d6657: mov    rdi,r12
    0x26d665a: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26d665f: lea    rcx,[rsp+0x23]
    0x26d6664: mov    QWORD PTR [rsp+0x40],rcx
    0x26d6669: mov    QWORD PTR [rsp+0x48],r13
    0x26d666e: mov    rcx,QWORD PTR [rsp+0x38]
    0x26d6673: mov    QWORD PTR [rsp+0x50],rcx
    0x26d6678: mov    r12,rax
    0x26d667b: mov    eax,DWORD PTR [r14]
    0x26d667e: mov    DWORD PTR [rsp+0x58],eax
    0x26d6682: movups xmm0,XMMWORD PTR [rsp+0x40]
    0x26d6687: movups xmm1,XMMWORD PTR [rsp+0x50]
    0x26d668c: movups XMMWORD PTR [rsp+0x10],xmm1
    0x26d6691: movups XMMWORD PTR [rsp],xmm0
    0x26d6695: lea    rbp,[rsp+0x60]
    0x26d669a: mov    rdi,rbp
    0x26d669d: call   26d6720 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::BehaviorTree::IsNearFalloutNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0, void>(GameCore::AI::BehaviorTree::IsNearFalloutNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0)>
    0x26d66a2: mov    rdi,QWORD PTR [rsp+0x30]
    0x26d66a7: mov    rsi,r12
    0x26d66aa: mov    edx,DWORD PTR [rsp+0x24]
    0x26d66ae: mov    rcx,rbp
    0x26d66b1: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x26d66b6: mov    rdi,rbp
    0x26d66b9: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26d66be: add    r14,0x4
    0x26d66c2: cmp    r15,r14
    0x26d66c5: jne    26d6630
    0x26d66cb: add    r13,0x118
    0x26d66d2: cmp    r13,QWORD PTR [rsp+0x28]
    0x26d66d7: jne    26d6610
    0x26d66dd: xor    eax,eax
    0x26d66df: cmp    BYTE PTR [rsp+0x23],0x0
    0x26d66e4: sete   al
    0x26d66e7: lea    eax,[rax+rax*1]
    0x26d66ea: add    eax,0x1
    0x26d66ed: jmp    26d66f4
    0x26d66ef: mov    eax,0x3
    0x26d66f4: add    rsp,0x98
    0x26d66fb: pop    rbx
    0x26d66fc: pop    r12
    0x26d66fe: pop    r13
    0x26d6700: pop    r14
    0x26d6702: pop    r15
    0x26d6704: pop    rbp
    0x26d6705: ret
    0x26d6706: mov    rbx,rax
    0x26d6709: lea    rdi,[rsp+0x60]
    0x26d670e: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26d6713: mov    rdi,rbx
    0x26d6716: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d6580);
}

// XP2 pending 0x26d6760
const char * IsNearFalloutNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d6760: mov    rdi,rcx
    0x26d6763: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d6760);
}

} // namespace xp2::GameCore::AI::BehaviorTree
