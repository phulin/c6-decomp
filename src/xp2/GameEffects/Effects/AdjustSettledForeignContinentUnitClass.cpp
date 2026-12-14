#include "xp2/GameEffects/Effects/AdjustSettledForeignContinentUnitClass.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d6b40
const char * AdjustSettledForeignContinentUnitClass::GetTypeName() {
    /* XP2 assembly
    0x23d6b40: lea    rax,[rip+0xacce4d]        # 2ea3994 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe264>
    0x23d6b47: ret
    */
    xp2::unimplemented(0x23d6b40);
}

// XP2 pending 0x23d6b50
void AdjustSettledForeignContinentUnitClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6b50: ret
    */
    xp2::unimplemented(0x23d6b50);
}

// XP2 pending 0x2438300
AdjustSettledForeignContinentUnitClass::~AdjustSettledForeignContinentUnitClass() {
    /* XP2 assembly
    0x2438300: push   rbx
    0x2438301: mov    rbx,rdi
    0x2438304: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438309: mov    rdi,rbx
    0x243830c: pop    rbx
    0x243830d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438300);
}

// XP2 pending 0x260c7c0
AdjustSettledForeignContinentUnitClass::AdjustSettledForeignContinentUnitClass() {
    /* XP2 assembly
    0x260c7c0: push   rbx
    0x260c7c1: mov    rbx,rdi
    0x260c7c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x260c7c9: mov    rax,QWORD PTR [rip+0x1510e30]        # 3b1d600 <vtable for GameEffects::Effects::AdjustSettledForeignContinentUnitClass+0xc0c58>
    0x260c7d0: add    rax,0x10
    0x260c7d4: mov    QWORD PTR [rbx],rax
    0x260c7d7: pop    rbx
    0x260c7d8: ret
    */
    xp2::unimplemented(0x260c7c0);
}

} // namespace xp2::GameEffects::Effects
