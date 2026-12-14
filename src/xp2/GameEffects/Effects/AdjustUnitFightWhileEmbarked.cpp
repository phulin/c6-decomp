#include "xp2/GameEffects/Effects/AdjustUnitFightWhileEmbarked.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d7e50
const char * AdjustUnitFightWhileEmbarked::GetTypeName() {
    /* XP2 assembly
    0x23d7e50: lea    rax,[rip+0xacbe98]        # 2ea3cef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe5bf>
    0x23d7e57: ret
    */
    xp2::unimplemented(0x23d7e50);
}

// XP2 pending 0x23d7e60
void AdjustUnitFightWhileEmbarked::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7e60: ret
    */
    xp2::unimplemented(0x23d7e60);
}

// XP2 pending 0x2438590
AdjustUnitFightWhileEmbarked::~AdjustUnitFightWhileEmbarked() {
    /* XP2 assembly
    0x2438590: push   rbx
    0x2438591: mov    rbx,rdi
    0x2438594: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438599: mov    rdi,rbx
    0x243859c: pop    rbx
    0x243859d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438590);
}

// XP2 pending 0x2612de0
AdjustUnitFightWhileEmbarked::AdjustUnitFightWhileEmbarked() {
    /* XP2 assembly
    0x2612de0: push   rbx
    0x2612de1: mov    rbx,rdi
    0x2612de4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2612de9: mov    rax,QWORD PTR [rip+0x150a720]        # 3b1d510 <vtable for GameEffects::Effects::AdjustUnitFightWhileEmbarked+0xbff88>
    0x2612df0: add    rax,0x10
    0x2612df4: mov    QWORD PTR [rbx],rax
    0x2612df7: pop    rbx
    0x2612df8: ret
    */
    xp2::unimplemented(0x2612de0);
}

} // namespace xp2::GameEffects::Effects
