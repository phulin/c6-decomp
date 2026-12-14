#include "xp2/GameEffects/Effects/AdjustUnitOwner.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2359ec0
const char * AdjustUnitOwner::GetTypeName() {
    /* XP2 assembly
    0x2359ec0: lea    rax,[rip+0xb3f412]        # 2e992d9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3ba9>
    0x2359ec7: ret
    */
    xp2::unimplemented(0x2359ec0);
}

// XP2 pending 0x2359ed0
void AdjustUnitOwner::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359ed0: ret
    */
    xp2::unimplemented(0x2359ed0);
}

// XP2 pending 0x2433470
AdjustUnitOwner::~AdjustUnitOwner() {
    /* XP2 assembly
    0x2433470: push   rbx
    0x2433471: mov    rbx,rdi
    0x2433474: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433479: mov    rdi,rbx
    0x243347c: pop    rbx
    0x243347d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433470);
}

// XP2 pending 0x24c43e0
AdjustUnitOwner::AdjustUnitOwner() {
    /* XP2 assembly
    0x24c43e0: push   rbx
    0x24c43e1: mov    rbx,rdi
    0x24c43e4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c43e9: mov    rax,QWORD PTR [rip+0x1659f00]        # 3b1e2f0 <vtable for GameEffects::Effects::AdjustUnitOwner+0xda1d8>
    0x24c43f0: add    rax,0x10
    0x24c43f4: mov    QWORD PTR [rbx],rax
    0x24c43f7: pop    rbx
    0x24c43f8: ret
    */
    xp2::unimplemented(0x24c43e0);
}

} // namespace xp2::GameEffects::Effects
