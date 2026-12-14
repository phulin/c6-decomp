#include "xp2/GameCore/AI/Control/UnitEvaluator.hpp"

namespace xp2::GameCore::AI::Control {

// XP2 pending 0x213d500
UnitEvaluator::UnitEvaluator() {
    /* XP2 assembly
    0x213d500: mov    rax,QWORD PTR [rip+0x19d6e99]        # 3b143a0 <vtable for GameCore::AI::Control::UnitEvaluator+0xf71c8>
    0x213d507: add    rax,0x10
    0x213d50b: mov    QWORD PTR [rdi],rax
    0x213d50e: ret
    */
    xp2::unimplemented(0x213d500);
}

// XP2 pending 0x213d5d0
bool UnitEvaluator::IsDoneRecruiting() const {
    /* XP2 assembly
    0x213d5d0: xor    eax,eax
    0x213d5d2: ret
    */
    xp2::unimplemented(0x213d5d0);
}

} // namespace xp2::GameCore::AI::Control
