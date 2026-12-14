#include "xp2/GameEffects/Effects/PlayerAdjustEnvoysNonSpecialty.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236fdb0
const char * PlayerAdjustEnvoysNonSpecialty::GetTypeName() {
    /* XP2 assembly
    0x236fdb0: lea    rax,[rip+0xb2b76c]        # 2e9b523 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5df3>
    0x236fdb7: ret
    */
    xp2::unimplemented(0x236fdb0);
}

// XP2 pending 0x236fdc0
void PlayerAdjustEnvoysNonSpecialty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236fdc0: ret
    */
    xp2::unimplemented(0x236fdc0);
}

// XP2 pending 0x2434b80
PlayerAdjustEnvoysNonSpecialty::~PlayerAdjustEnvoysNonSpecialty() {
    /* XP2 assembly
    0x2434b80: push   rbx
    0x2434b81: mov    rbx,rdi
    0x2434b84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434b89: mov    rdi,rbx
    0x2434b8c: pop    rbx
    0x2434b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434b80);
}

// XP2 pending 0x24f5670
PlayerAdjustEnvoysNonSpecialty::PlayerAdjustEnvoysNonSpecialty() {
    /* XP2 assembly
    0x24f5670: push   rbx
    0x24f5671: mov    rbx,rdi
    0x24f5674: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f5679: mov    rax,QWORD PTR [rip+0x161d928]        # 3b12fa8 <vtable for GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty+0xc90f0>
    0x24f5680: add    rax,0x10
    0x24f5684: mov    QWORD PTR [rbx],rax
    0x24f5687: pop    rbx
    0x24f5688: ret
    */
    xp2::unimplemented(0x24f5670);
}

} // namespace xp2::GameEffects::Effects
