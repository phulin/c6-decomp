#include "xp2/GameEffects/Effects/AdjustPlayerJointWarPlunder.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234f260
const char * AdjustPlayerJointWarPlunder::GetTypeName() {
    /* XP2 assembly
    0x234f260: lea    rax,[rip+0xb48e91]        # 2e980f8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x29c8>
    0x234f267: ret
    */
    xp2::unimplemented(0x234f260);
}

// XP2 pending 0x234f270
void AdjustPlayerJointWarPlunder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f270: ret
    */
    xp2::unimplemented(0x234f270);
}

// XP2 pending 0x24321b0
AdjustPlayerJointWarPlunder::~AdjustPlayerJointWarPlunder() {
    /* XP2 assembly
    0x24321b0: push   rbx
    0x24321b1: mov    rbx,rdi
    0x24321b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24321b9: mov    rdi,rbx
    0x24321bc: pop    rbx
    0x24321bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24321b0);
}

// XP2 pending 0x2497d80
AdjustPlayerJointWarPlunder::AdjustPlayerJointWarPlunder() {
    /* XP2 assembly
    0x2497d80: push   rbx
    0x2497d81: mov    rbx,rdi
    0x2497d84: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2497d89: mov    rax,QWORD PTR [rip+0x16772d0]        # 3b0f060 <vtable for GameEffects::Effects::AdjustPlayerJointWarPlunder+0xd0048>
    0x2497d90: add    rax,0x10
    0x2497d94: mov    QWORD PTR [rbx],rax
    0x2497d97: pop    rbx
    0x2497d98: ret
    */
    xp2::unimplemented(0x2497d80);
}

} // namespace xp2::GameEffects::Effects
