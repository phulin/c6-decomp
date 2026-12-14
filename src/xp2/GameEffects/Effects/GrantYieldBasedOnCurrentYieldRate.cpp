#include "xp2/GameEffects/Effects/GrantYieldBasedOnCurrentYieldRate.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236ed60
const char * GrantYieldBasedOnCurrentYieldRate::GetTypeName() {
    /* XP2 assembly
    0x236ed60: lea    rax,[rip+0xaa4db6]        # 2e13b1d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x206d>
    0x236ed67: ret
    */
    xp2::unimplemented(0x236ed60);
}

// XP2 pending 0x236ed70
void GrantYieldBasedOnCurrentYieldRate::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236ed70: ret
    */
    xp2::unimplemented(0x236ed70);
}

// XP2 pending 0x2434a50
GrantYieldBasedOnCurrentYieldRate::~GrantYieldBasedOnCurrentYieldRate() {
    /* XP2 assembly
    0x2434a50: push   rbx
    0x2434a51: mov    rbx,rdi
    0x2434a54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434a59: mov    rdi,rbx
    0x2434a5c: pop    rbx
    0x2434a5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434a50);
}

// XP2 pending 0x24f2af0
GrantYieldBasedOnCurrentYieldRate::GrantYieldBasedOnCurrentYieldRate() {
    /* XP2 assembly
    0x24f2af0: push   rbx
    0x24f2af1: mov    rbx,rdi
    0x24f2af4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f2af9: mov    rax,QWORD PTR [rip+0x161b480]        # 3b0df80 <vtable for GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate+0xc45b8>
    0x24f2b00: add    rax,0x10
    0x24f2b04: mov    QWORD PTR [rbx],rax
    0x24f2b07: add    rbx,0x10
    0x24f2b0b: mov    rdi,rbx
    0x24f2b0e: pop    rbx
    0x24f2b0f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x24f2af0);
}

} // namespace xp2::GameEffects::Effects
