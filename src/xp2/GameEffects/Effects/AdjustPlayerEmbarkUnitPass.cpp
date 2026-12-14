#include "xp2/GameEffects/Effects/AdjustPlayerEmbarkUnitPass.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234e4e0
const char * AdjustPlayerEmbarkUnitPass::GetTypeName() {
    /* XP2 assembly
    0x234e4e0: lea    rax,[rip+0xb49a2a]        # 2e97f11 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x27e1>
    0x234e4e7: ret
    */
    xp2::unimplemented(0x234e4e0);
}

// XP2 pending 0x234e4f0
void AdjustPlayerEmbarkUnitPass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e4f0: ret
    */
    xp2::unimplemented(0x234e4f0);
}

// XP2 pending 0x2432020
AdjustPlayerEmbarkUnitPass::~AdjustPlayerEmbarkUnitPass() {
    /* XP2 assembly
    0x2432020: push   rbx
    0x2432021: mov    rbx,rdi
    0x2432024: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432029: mov    rdi,rbx
    0x243202c: pop    rbx
    0x243202d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432020);
}

// XP2 pending 0x2494180
AdjustPlayerEmbarkUnitPass::AdjustPlayerEmbarkUnitPass() {
    /* XP2 assembly
    0x2494180: push   rbx
    0x2494181: mov    rbx,rdi
    0x2494184: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2494189: mov    rax,QWORD PTR [rip+0x1675110]        # 3b092a0 <vtable for GameEffects::Effects::AdjustPlayerEmbarkUnitPass+0xca968>
    0x2494190: add    rax,0x10
    0x2494194: mov    QWORD PTR [rbx],rax
    0x2494197: pop    rbx
    0x2494198: ret
    */
    xp2::unimplemented(0x2494180);
}

} // namespace xp2::GameEffects::Effects
