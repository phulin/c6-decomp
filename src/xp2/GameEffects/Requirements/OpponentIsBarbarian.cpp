#include "xp2/GameEffects/Requirements/OpponentIsBarbarian.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b67a0
void OpponentIsBarbarian::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b67a0: ret
    */
    xp2::unimplemented(0x23b67a0);
}

// XP2 pending 0x24370d0
OpponentIsBarbarian::~OpponentIsBarbarian() {
    /* XP2 assembly
    0x24370d0: push   rbx
    0x24370d1: mov    rbx,rdi
    0x24370d4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24370d9: mov    rdi,rbx
    0x24370dc: pop    rbx
    0x24370dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24370d0);
}

// XP2 pending 0x25b6720
OpponentIsBarbarian::OpponentIsBarbarian() {
    /* XP2 assembly
    0x25b6720: push   rbx
    0x25b6721: mov    rbx,rdi
    0x25b6724: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b6729: mov    rax,QWORD PTR [rip+0x156a810]        # 3b20f40 <vtable for GameEffects::Requirements::OpponentIsBarbarian+0xca888>
    0x25b6730: add    rax,0x10
    0x25b6734: mov    QWORD PTR [rbx],rax
    0x25b6737: pop    rbx
    0x25b6738: ret
    */
    xp2::unimplemented(0x25b6720);
}

} // namespace xp2::GameEffects::Requirements
