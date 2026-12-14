#include "xp2/GameEffects/Effects/AdjustPlayerLevyDiscount.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234f340
const char * AdjustPlayerLevyDiscount::GetTypeName() {
    /* XP2 assembly
    0x234f340: lea    rax,[rip+0xb48dd7]        # 2e9811e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x29ee>
    0x234f347: ret
    */
    xp2::unimplemented(0x234f340);
}

// XP2 pending 0x234f350
void AdjustPlayerLevyDiscount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f350: ret
    */
    xp2::unimplemented(0x234f350);
}

// XP2 pending 0x24321d0
AdjustPlayerLevyDiscount::~AdjustPlayerLevyDiscount() {
    /* XP2 assembly
    0x24321d0: push   rbx
    0x24321d1: mov    rbx,rdi
    0x24321d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24321d9: mov    rdi,rbx
    0x24321dc: pop    rbx
    0x24321dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24321d0);
}

// XP2 pending 0x24982e0
AdjustPlayerLevyDiscount::AdjustPlayerLevyDiscount() {
    /* XP2 assembly
    0x24982e0: push   rbx
    0x24982e1: mov    rbx,rdi
    0x24982e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24982e9: mov    rax,QWORD PTR [rip+0x1686360]        # 3b1e650 <vtable for GameEffects::Effects::AdjustPlayerLevyDiscount+0xdf598>
    0x24982f0: add    rax,0x10
    0x24982f4: mov    QWORD PTR [rbx],rax
    0x24982f7: pop    rbx
    0x24982f8: ret
    */
    xp2::unimplemented(0x24982e0);
}

} // namespace xp2::GameEffects::Effects
