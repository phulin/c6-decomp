#include "xp2/GameCore/AI/BehaviorTree/HasValidTargetNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d61f0
GameCore::AI::BehaviorTree::ACTION_STATE HasValidTargetNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d61f0: push   rbp
    0x26d61f1: push   r15
    0x26d61f3: push   r14
    0x26d61f5: push   r13
    0x26d61f7: push   r12
    0x26d61f9: push   rbx
    0x26d61fa: sub    rsp,0x88
    0x26d6201: mov    rbp,r8
    0x26d6204: mov    r14,rcx
    0x26d6207: lea    rdi,[rsp+0x8]
    0x26d620c: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d6211: mov    rdi,r14
    0x26d6214: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d6219: mov    rbx,rax
    0x26d621c: mov    rdi,rbp
    0x26d621f: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d6224: lea    rdx,[rsp+0x8]
    0x26d6229: mov    rdi,rbx
    0x26d622c: mov    esi,eax
    0x26d622e: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d6233: lea    rbp,[rsp+0x8]
    0x26d6238: mov    rdi,rbp
    0x26d623b: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d6240: mov    rbx,rax
    0x26d6243: mov    rdi,rbp
    0x26d6246: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d624b: mov    r15,rax
    0x26d624e: cmp    rbx,r15
    0x26d6251: je     26d62fd
    0x26d6257: lea    r12,[rsp+0x20]
    0x26d625c: nop    DWORD PTR [rax+0x0]
    0x26d6260: mov    ebp,DWORD PTR [rbx]
    0x26d6262: mov    rdi,r14
    0x26d6265: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d626a: mov    rdi,rax
    0x26d626d: mov    esi,ebp
    0x26d626f: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d6274: mov    rbp,rax
    0x26d6277: test   rbp,rbp
    0x26d627a: je     26d62f0
    0x26d627c: mov    rdi,r12
    0x26d627f: mov    rsi,rbp
    0x26d6282: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d6287: mov    rdi,r12
    0x26d628a: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d628f: test   al,al
    0x26d6291: je     26d62f0
    0x26d6293: mov    rdi,rbp
    0x26d6296: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d629b: mov    rdi,rax
    0x26d629e: call   1e934a0 <GameCore::Unit::GreatPerson::IsGreatPerson() const@plt>
    0x26d62a3: test   al,al
    0x26d62a5: je     26d62f0
    0x26d62a7: mov    rdi,r12
    0x26d62aa: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x26d62af: mov    rdi,rbp
    0x26d62b2: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d62b7: mov    r13,rax
    0x26d62ba: mov    rdi,rsp
    0x26d62bd: mov    rsi,rbp
    0x26d62c0: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d62c5: mov    rdi,r13
    0x26d62c8: mov    rsi,rsp
    0x26d62cb: mov    rdx,r12
    0x26d62ce: call   1eacfa0 <GameCore::Unit::GreatPerson::CanActivate(GameCore::PlotCoord, GameCore::Requirements::Results&) const@plt>
    0x26d62d3: test   al,al
    0x26d62d5: jne    26d62f0
    0x26d62d7: mov    esi,0xffffffff
    0x26d62dc: mov    rdi,rbp
    0x26d62df: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26d62e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d62f0: add    rbx,0x4
    0x26d62f4: cmp    r15,rbx
    0x26d62f7: jne    26d6260
    0x26d62fd: lea    rdi,[rsp+0x8]
    0x26d6302: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6307: mov    eax,0x1
    0x26d630c: add    rsp,0x88
    0x26d6313: pop    rbx
    0x26d6314: pop    r12
    0x26d6316: pop    r13
    0x26d6318: pop    r14
    0x26d631a: pop    r15
    0x26d631c: pop    rbp
    0x26d631d: ret
    0x26d631e: jmp    26d6324
    0x26d6320: jmp    26d6324
    0x26d6322: jmp    26d6324
    0x26d6324: mov    rbx,rax
    0x26d6327: lea    rdi,[rsp+0x8]
    0x26d632c: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6331: mov    rdi,rbx
    0x26d6334: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d61f0);
}

// XP2 pending 0x26d6340
const char * HasValidTargetNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d6340: lea    rax,[rip+0x726a0b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d6347: ret
    */
    xp2::unimplemented(0x26d6340);
}

} // namespace xp2::GameCore::AI::BehaviorTree
