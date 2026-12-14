#include "xp2/GameEffects/Requirements/UnitTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23988b0
void UnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23988b0: ret
    */
    xp2::unimplemented(0x23988b0);
}

// XP2 pending 0x2435730
UnitTypeMatches::~UnitTypeMatches() {
    /* XP2 assembly
    0x2435730: push   rbx
    0x2435731: mov    rbx,rdi
    0x2435734: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435739: mov    rdi,rbx
    0x243573c: pop    rbx
    0x243573d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435730);
}

// XP2 pending 0x255fe70
UnitTypeMatches::UnitTypeMatches() {
    /* XP2 assembly
    0x255fe70: push   rbx
    0x255fe71: mov    rbx,rdi
    0x255fe74: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x255fe79: mov    rax,QWORD PTR [rip+0x15b8138]        # 3b17fb8 <vtable for GameEffects::Requirements::UnitTypeMatches+0xc89a0>
    0x255fe80: add    rax,0x10
    0x255fe84: mov    QWORD PTR [rbx],rax
    0x255fe87: pop    rbx
    0x255fe88: ret
    */
    xp2::unimplemented(0x255fe70);
}

} // namespace xp2::GameEffects::Requirements
