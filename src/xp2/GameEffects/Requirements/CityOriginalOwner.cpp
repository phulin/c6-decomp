#include "xp2/GameEffects/Requirements/CityOriginalOwner.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23778e0
void CityOriginalOwner::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23778e0: ret
    */
    xp2::unimplemented(0x23778e0);
}

// XP2 pending 0x2434fe0
CityOriginalOwner::~CityOriginalOwner() {
    /* XP2 assembly
    0x2434fe0: push   rbx
    0x2434fe1: mov    rbx,rdi
    0x2434fe4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2434fe9: mov    rdi,rbx
    0x2434fec: pop    rbx
    0x2434fed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434fe0);
}

// XP2 pending 0x2505180
CityOriginalOwner::CityOriginalOwner() {
    /* XP2 assembly
    0x2505180: push   rbx
    0x2505181: mov    rbx,rdi
    0x2505184: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2505189: mov    rax,QWORD PTR [rip+0x1610e00]        # 3b15f90 <vtable for GameEffects::Requirements::CityOriginalOwner+0xcadf8>
    0x2505190: add    rax,0x10
    0x2505194: mov    QWORD PTR [rbx],rax
    0x2505197: pop    rbx
    0x2505198: ret
    */
    xp2::unimplemented(0x2505180);
}

} // namespace xp2::GameEffects::Requirements
