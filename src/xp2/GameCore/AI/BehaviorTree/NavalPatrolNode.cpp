#include "xp2/GameCore/AI/BehaviorTree/NavalPatrolNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26e9580
GameCore::AI::BehaviorTree::ACTION_STATE NavalPatrolNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26e9580: push   rbp
    0x26e9581: push   r15
    0x26e9583: push   r14
    0x26e9585: push   rbx
    0x26e9586: sub    rsp,0x18
    0x26e958a: mov    r15,rdx
    0x26e958d: mov    rbx,rsi
    0x26e9590: mov    rdi,rsp
    0x26e9593: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e9598: mov    rdi,rbx
    0x26e959b: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26e95a0: mov    r14,rax
    0x26e95a3: mov    rdi,r15
    0x26e95a6: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26e95ab: mov    rdx,rsp
    0x26e95ae: mov    rdi,r14
    0x26e95b1: mov    esi,eax
    0x26e95b3: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26e95b8: mov    rbx,rsp
    0x26e95bb: mov    rdi,rbx
    0x26e95be: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26e95c3: xor    ebp,ebp
    0x26e95c5: test   eax,eax
    0x26e95c7: sete   bpl
    0x26e95cb: or     ebp,0x2
    0x26e95ce: mov    rdi,rbx
    0x26e95d1: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e95d6: mov    eax,ebp
    0x26e95d8: add    rsp,0x18
    0x26e95dc: pop    rbx
    0x26e95dd: pop    r14
    0x26e95df: pop    r15
    0x26e95e1: pop    rbp
    0x26e95e2: ret
    0x26e95e3: mov    rbx,rax
    0x26e95e6: mov    rdi,rsp
    0x26e95e9: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e95ee: mov    rdi,rbx
    0x26e95f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26e9580);
}

// XP2 pending 0x26e9600
const char * NavalPatrolNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26e9600: mov    rdi,rcx
    0x26e9603: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26e9600);
}

// XP2 pending 0x26e9610
void NavalPatrolNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26e9610: push   rbp
    0x26e9611: push   r15
    0x26e9613: push   r14
    0x26e9615: push   r13
    0x26e9617: push   r12
    0x26e9619: push   rbx
    0x26e961a: sub    rsp,0x78
    0x26e961e: mov    r14,rcx
    0x26e9621: mov    rbp,rsi
    0x26e9624: lea    rdi,[rsp+0x28]
    0x26e9629: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e962e: mov    rdi,r14
    0x26e9631: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26e9636: mov    rbx,rax
    0x26e9639: mov    rdi,rbp
    0x26e963c: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26e9641: lea    rdx,[rsp+0x28]
    0x26e9646: mov    rdi,rbx
    0x26e9649: mov    esi,eax
    0x26e964b: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26e9650: lea    rbp,[rsp+0x28]
    0x26e9655: mov    rdi,rbp
    0x26e9658: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26e965d: mov    rbx,rax
    0x26e9660: mov    rdi,rbp
    0x26e9663: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26e9668: mov    r15,rax
    0x26e966b: cmp    rbx,r15
    0x26e966e: je     26e97a5
    0x26e9674: lea    r12,[rsp+0x60]
    0x26e9679: nop    DWORD PTR [rax+0x0]
    0x26e9680: mov    rdi,r14
    0x26e9683: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26e9688: mov    esi,DWORD PTR [rbx]
    0x26e968a: mov    rdi,rax
    0x26e968d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26e9692: mov    r13,rax
    0x26e9695: mov    rdi,r12
    0x26e9698: call   1f42af0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26e969d: test   r13,r13
    0x26e96a0: je     26e9790
    0x26e96a6: mov    rdi,r13
    0x26e96a9: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26e96ae: test   al,al
    0x26e96b0: jne    26e9790
    0x26e96b6: mov    rdi,r13
    0x26e96b9: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26e96be: mov    rdi,rax
    0x26e96c1: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26e96c6: test   al,al
    0x26e96c8: je     26e9790
    0x26e96ce: lea    rdi,[rsp+0x18]
    0x26e96d3: mov    rsi,r13
    0x26e96d6: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26e96db: xor    esi,esi
    0x26e96dd: lea    rbp,[rsp+0x40]
    0x26e96e2: mov    rdi,rbp
    0x26e96e5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26e96ea: lea    rdi,[rsp+0x18]
    0x26e96ef: mov    rsi,rbp
    0x26e96f2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26e96f7: test   al,al
    0x26e96f9: je     26e9790
    0x26e96ff: mov    QWORD PTR [rsp],0x0
    0x26e9707: xor    edx,edx
    0x26e9709: mov    r9d,0x1
    0x26e970f: lea    rdi,[rsp+0x10]
    0x26e9714: mov    rsi,r13
    0x26e9717: mov    rcx,r14
    0x26e971a: mov    r8,r12
    0x26e971d: call   1faaa10 <GameCore::AI::Homeland::FindExplorationPoint(GameCore::Unit::Instance const*, unsigned int, GameCore::Player::Instance const&, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >&, bool, GameCore::Interfaces::ILogFile1*)@plt>
    0x26e9722: mov    esi,0x1
    0x26e9727: mov    rdi,r13
    0x26e972a: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26e972f: lea    rdi,[rsp+0x10]
    0x26e9734: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26e9739: test   al,al
    0x26e973b: je     26e9790
    0x26e973d: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26e9742: mov    rbp,rax
    0x26e9745: mov    rax,QWORD PTR [rbp+0x0]
    0x26e9749: mov    rax,QWORD PTR [rax+0x68]
    0x26e974d: mov    QWORD PTR [rsp+0x20],rax
    0x26e9752: mov    esi,DWORD PTR [rsp+0x10]
    0x26e9756: mov    edx,DWORD PTR [rsp+0x14]
    0x26e975a: xor    ecx,ecx
    0x26e975c: lea    rax,[rsp+0x40]
    0x26e9761: mov    rdi,rax
    0x26e9764: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26e9769: xor    ecx,ecx
    0x26e976b: mov    rdi,rbp
    0x26e976e: mov    rsi,r13
    0x26e9771: lea    rbp,[rsp+0x40]
    0x26e9776: mov    rdx,rbp
    0x26e9779: call   QWORD PTR [rsp+0x20]
    0x26e977d: mov    rdi,rbp
    0x26e9780: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26e9785: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26e9790: mov    rdi,r12
    0x26e9793: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e9798: add    rbx,0x4
    0x26e979c: cmp    r15,rbx
    0x26e979f: jne    26e9680
    0x26e97a5: lea    rdi,[rsp+0x28]
    0x26e97aa: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e97af: add    rsp,0x78
    0x26e97b3: pop    rbx
    0x26e97b4: pop    r12
    0x26e97b6: pop    r13
    0x26e97b8: pop    r14
    0x26e97ba: pop    r15
    0x26e97bc: pop    rbp
    0x26e97bd: ret
    0x26e97be: mov    rbx,rax
    0x26e97c1: jmp    26e97ef
    0x26e97c3: mov    rbx,rax
    0x26e97c6: lea    rdi,[rsp+0x40]
    0x26e97cb: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26e97d0: jmp    26e97e5
    0x26e97d2: jmp    26e97e2
    0x26e97d4: jmp    26e97e2
    0x26e97d6: jmp    26e97e2
    0x26e97d8: mov    rbx,rax
    0x26e97db: jmp    26e97ef
    0x26e97dd: mov    rbx,rax
    0x26e97e0: jmp    26e97ef
    0x26e97e2: mov    rbx,rax
    0x26e97e5: lea    rdi,[rsp+0x60]
    0x26e97ea: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e97ef: lea    rdi,[rsp+0x28]
    0x26e97f4: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26e97f9: mov    rdi,rbx
    0x26e97fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26e9610);
}

} // namespace xp2::GameCore::AI::BehaviorTree
