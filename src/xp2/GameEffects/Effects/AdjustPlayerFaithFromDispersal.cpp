#include "xp2/GameEffects/Effects/AdjustPlayerFaithFromDispersal.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234e690
const char * AdjustPlayerFaithFromDispersal::GetTypeName() {
    /* XP2 assembly
    0x234e690: lea    rax,[rip+0xac42e0]        # 2e12977 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xec7>
    0x234e697: ret
    */
    xp2::unimplemented(0x234e690);
}

// XP2 pending 0x234e6a0
void AdjustPlayerFaithFromDispersal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e6a0: ret
    */
    xp2::unimplemented(0x234e6a0);
}

// XP2 pending 0x2432060
AdjustPlayerFaithFromDispersal::~AdjustPlayerFaithFromDispersal() {
    /* XP2 assembly
    0x2432060: push   rbx
    0x2432061: mov    rbx,rdi
    0x2432064: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432069: mov    rdi,rbx
    0x243206c: pop    rbx
    0x243206d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432060);
}

// XP2 pending 0x2494c40
AdjustPlayerFaithFromDispersal::AdjustPlayerFaithFromDispersal() {
    /* XP2 assembly
    0x2494c40: push   rbx
    0x2494c41: mov    rbx,rdi
    0x2494c44: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2494c49: mov    rax,QWORD PTR [rip+0x167d8f8]        # 3b12548 <vtable for GameEffects::Effects::AdjustPlayerFaithFromDispersal+0xd3ad0>
    0x2494c50: add    rax,0x10
    0x2494c54: mov    QWORD PTR [rbx],rax
    0x2494c57: pop    rbx
    0x2494c58: ret
    */
    xp2::unimplemented(0x2494c40);
}

} // namespace xp2::GameEffects::Effects
