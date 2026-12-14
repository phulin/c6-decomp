#include "xp2/GameEffects/Requirements/UnitIsCombat.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23979c0
void UnitIsCombat::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23979c0: ret
    */
    xp2::unimplemented(0x23979c0);
}

// XP2 pending 0x24356d0
UnitIsCombat::~UnitIsCombat() {
    /* XP2 assembly
    0x24356d0: push   rbx
    0x24356d1: mov    rbx,rdi
    0x24356d4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24356d9: mov    rdi,rbx
    0x24356dc: pop    rbx
    0x24356dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24356d0);
}

// XP2 pending 0x255ce50
UnitIsCombat::UnitIsCombat() {
    /* XP2 assembly
    0x255ce50: push   rbx
    0x255ce51: mov    rbx,rdi
    0x255ce54: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x255ce59: mov    rax,QWORD PTR [rip+0x15b4db0]        # 3b11c10 <vtable for GameEffects::Requirements::UnitIsCombat+0xc28f8>
    0x255ce60: add    rax,0x10
    0x255ce64: mov    QWORD PTR [rbx],rax
    0x255ce67: pop    rbx
    0x255ce68: ret
    */
    xp2::unimplemented(0x255ce50);
}

} // namespace xp2::GameEffects::Requirements
