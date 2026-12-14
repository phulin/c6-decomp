#include "xp2/GameEffects/Effects/AdjustUnitIgnoreShores.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2358b30
const char * AdjustUnitIgnoreShores::GetTypeName() {
    /* XP2 assembly
    0x2358b30: lea    rax,[rip+0xb405e0]        # 2e99117 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39e7>
    0x2358b37: ret
    */
    xp2::unimplemented(0x2358b30);
}

// XP2 pending 0x2358b40
void AdjustUnitIgnoreShores::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358b40: ret
    */
    xp2::unimplemented(0x2358b40);
}

// XP2 pending 0x24331e0
AdjustUnitIgnoreShores::~AdjustUnitIgnoreShores() {
    /* XP2 assembly
    0x24331e0: push   rbx
    0x24331e1: mov    rbx,rdi
    0x24331e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24331e9: mov    rdi,rbx
    0x24331ec: pop    rbx
    0x24331ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24331e0);
}

// XP2 pending 0x24bedd0
AdjustUnitIgnoreShores::AdjustUnitIgnoreShores() {
    /* XP2 assembly
    0x24bedd0: push   rbx
    0x24bedd1: mov    rbx,rdi
    0x24bedd4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bedd9: mov    rax,QWORD PTR [rip+0x164add8]        # 3b09bb8 <vtable for GameEffects::Effects::AdjustUnitIgnoreShores+0xc64a0>
    0x24bede0: add    rax,0x10
    0x24bede4: mov    QWORD PTR [rbx],rax
    0x24bede7: pop    rbx
    0x24bede8: ret
    */
    xp2::unimplemented(0x24bedd0);
}

} // namespace xp2::GameEffects::Effects
