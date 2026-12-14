#include "xp2/GameCore/AI/BehaviorTree/OpRecruitEvaluator.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x2702b80
OpRecruitEvaluator::OpRecruitEvaluator(GameCore::AI::Operation::Operation & op, bool ongoing, int range) {
    /* XP2 assembly
    0x2702b80: push   rbp
    0x2702b81: push   r15
    0x2702b83: push   r14
    0x2702b85: push   rbx
    0x2702b86: push   rax
    0x2702b87: mov    r14d,ecx
    0x2702b8a: mov    r15d,edx
    0x2702b8d: mov    rbx,rsi
    0x2702b90: mov    rbp,rdi
    0x2702b93: call   1dfe380 <GameCore::AI::Control::UnitEvaluator::UnitEvaluator()@plt>
    0x2702b98: mov    rax,QWORD PTR [rip+0x14082e9]        # 3b0ae88 <vtable for GameCore::AI::BehaviorTree::OpRecruitEvaluator+0x56820>
    0x2702b9f: add    rax,0x10
    0x2702ba3: mov    QWORD PTR [rbp+0x0],rax
    0x2702ba7: mov    QWORD PTR [rbp+0x8],rbx
    0x2702bab: mov    BYTE PTR [rbp+0x10],r15b
    0x2702baf: mov    DWORD PTR [rbp+0x14],r14d
    0x2702bb3: add    rsp,0x8
    0x2702bb7: pop    rbx
    0x2702bb8: pop    r14
    0x2702bba: pop    r15
    0x2702bbc: pop    rbp
    0x2702bbd: ret
    */
    xp2::unimplemented(0x2702b80);
}

// XP2 pending 0x2702ee0
bool OpRecruitEvaluator::ChooseUnitsFrom(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & availableUnits) {
    /* XP2 assembly
    0x2702ee0: mov    rax,QWORD PTR [rdi+0x8]
    0x2702ee4: mov    ecx,DWORD PTR [rdi+0x14]
    0x2702ee7: movzx  edx,BYTE PTR [rdi+0x10]
    0x2702eeb: mov    rdi,rax
    0x2702eee: jmp    1ef7460 <GameCore::AI::Operation::Operation::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, bool, int)@plt>
    */
    xp2::unimplemented(0x2702ee0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
