#include "xp2/GameEffects/Effects/AdjustUnitHeal.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2358060
const char * AdjustUnitHeal::GetTypeName() {
    /* XP2 assembly
    0x2358060: lea    rax,[rip+0xb40ed0]        # 2e98f37 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3807>
    0x2358067: ret
    */
    xp2::unimplemented(0x2358060);
}

// XP2 pending 0x2358070
void AdjustUnitHeal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358070: ret
    */
    xp2::unimplemented(0x2358070);
}

// XP2 pending 0x24330e0
AdjustUnitHeal::~AdjustUnitHeal() {
    /* XP2 assembly
    0x24330e0: push   rbx
    0x24330e1: mov    rbx,rdi
    0x24330e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24330e9: mov    rdi,rbx
    0x24330ec: pop    rbx
    0x24330ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24330e0);
}

// XP2 pending 0x24bc2d0
AdjustUnitHeal::AdjustUnitHeal() {
    /* XP2 assembly
    0x24bc2d0: push   rbx
    0x24bc2d1: mov    rbx,rdi
    0x24bc2d4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bc2d9: mov    rax,QWORD PTR [rip+0x164ac28]        # 3b06f08 <vtable for GameEffects::Effects::AdjustUnitHeal+0xc3cf0>
    0x24bc2e0: add    rax,0x10
    0x24bc2e4: mov    QWORD PTR [rbx],rax
    0x24bc2e7: pop    rbx
    0x24bc2e8: ret
    */
    xp2::unimplemented(0x24bc2d0);
}

} // namespace xp2::GameEffects::Effects
