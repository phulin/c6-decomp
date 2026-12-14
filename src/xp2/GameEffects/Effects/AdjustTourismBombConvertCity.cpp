#include "xp2/GameEffects/Effects/AdjustTourismBombConvertCity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d6fa0
const char * AdjustTourismBombConvertCity::GetTypeName() {
    /* XP2 assembly
    0x23d6fa0: lea    rax,[rip+0xaccac0]        # 2ea3a67 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe337>
    0x23d6fa7: ret
    */
    xp2::unimplemented(0x23d6fa0);
}

// XP2 pending 0x23d6fb0
void AdjustTourismBombConvertCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6fb0: ret
    */
    xp2::unimplemented(0x23d6fb0);
}

// XP2 pending 0x2438380
AdjustTourismBombConvertCity::~AdjustTourismBombConvertCity() {
    /* XP2 assembly
    0x2438380: push   rbx
    0x2438381: mov    rbx,rdi
    0x2438384: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438389: mov    rdi,rbx
    0x243838c: pop    rbx
    0x243838d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438380);
}

// XP2 pending 0x260dd40
AdjustTourismBombConvertCity::AdjustTourismBombConvertCity() {
    /* XP2 assembly
    0x260dd40: push   rbx
    0x260dd41: mov    rbx,rdi
    0x260dd44: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260dd49: mov    rax,QWORD PTR [rip+0x15010b0]        # 3b0ee00 <vtable for GameEffects::Effects::AdjustTourismBombConvertCity+0xb21d8>
    0x260dd50: add    rax,0x10
    0x260dd54: mov    QWORD PTR [rbx],rax
    0x260dd57: pop    rbx
    0x260dd58: ret
    */
    xp2::unimplemented(0x260dd40);
}

} // namespace xp2::GameEffects::Effects
