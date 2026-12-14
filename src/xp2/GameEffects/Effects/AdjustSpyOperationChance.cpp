#include "xp2/GameEffects/Effects/AdjustSpyOperationChance.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2354350
const char * AdjustSpyOperationChance::GetTypeName() {
    /* XP2 assembly
    0x2354350: lea    rax,[rip+0xb44580]        # 2e988d7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x31a7>
    0x2354357: ret
    */
    xp2::unimplemented(0x2354350);
}

// XP2 pending 0x2354360
void AdjustSpyOperationChance::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2354360: ret
    */
    xp2::unimplemented(0x2354360);
}

// XP2 pending 0x24329e0
AdjustSpyOperationChance::~AdjustSpyOperationChance() {
    /* XP2 assembly
    0x24329e0: push   rbx
    0x24329e1: mov    rbx,rdi
    0x24329e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24329e9: mov    rdi,rbx
    0x24329ec: pop    rbx
    0x24329ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24329e0);
}

// XP2 pending 0x24ac4a0
AdjustSpyOperationChance::AdjustSpyOperationChance() {
    /* XP2 assembly
    0x24ac4a0: push   rbx
    0x24ac4a1: mov    rbx,rdi
    0x24ac4a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24ac4a9: mov    rax,QWORD PTR [rip+0x1672b40]        # 3b1eff0 <vtable for GameEffects::Effects::AdjustSpyOperationChance+0xddb28>
    0x24ac4b0: add    rax,0x10
    0x24ac4b4: mov    QWORD PTR [rbx],rax
    0x24ac4b7: pop    rbx
    0x24ac4b8: ret
    */
    xp2::unimplemented(0x24ac4a0);
}

} // namespace xp2::GameEffects::Effects
