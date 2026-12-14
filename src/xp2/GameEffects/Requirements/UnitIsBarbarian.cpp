#include "xp2/GameEffects/Requirements/UnitIsBarbarian.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2397910
void UnitIsBarbarian::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2397910: ret
    */
    xp2::unimplemented(0x2397910);
}

// XP2 pending 0x24356b0
UnitIsBarbarian::~UnitIsBarbarian() {
    /* XP2 assembly
    0x24356b0: push   rbx
    0x24356b1: mov    rbx,rdi
    0x24356b4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24356b9: mov    rdi,rbx
    0x24356bc: pop    rbx
    0x24356bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24356b0);
}

// XP2 pending 0x255c670
UnitIsBarbarian::UnitIsBarbarian() {
    /* XP2 assembly
    0x255c670: push   rbx
    0x255c671: mov    rbx,rdi
    0x255c674: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x255c679: mov    rax,QWORD PTR [rip+0x15c33b0]        # 3b1fa30 <vtable for GameEffects::Requirements::UnitIsBarbarian+0xd07f8>
    0x255c680: add    rax,0x10
    0x255c684: mov    QWORD PTR [rbx],rax
    0x255c687: pop    rbx
    0x255c688: ret
    */
    xp2::unimplemented(0x255c670);
}

} // namespace xp2::GameEffects::Requirements
