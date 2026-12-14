#include "xp2/GameEffects/Effects/AdjustPlayerTerrainWorkImpassableModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d53f0
const char * AdjustPlayerTerrainWorkImpassableModifier::GetTypeName() {
    /* XP2 assembly
    0x23d53f0: lea    rax,[rip+0xace15f]        # 2ea3556 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xde26>
    0x23d53f7: ret
    */
    xp2::unimplemented(0x23d53f0);
}

// XP2 pending 0x23d5400
void AdjustPlayerTerrainWorkImpassableModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d5400: ret
    */
    xp2::unimplemented(0x23d5400);
}

// XP2 pending 0x24380c0
AdjustPlayerTerrainWorkImpassableModifier::~AdjustPlayerTerrainWorkImpassableModifier() {
    /* XP2 assembly
    0x24380c0: push   rbx
    0x24380c1: mov    rbx,rdi
    0x24380c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24380c9: mov    rdi,rbx
    0x24380cc: pop    rbx
    0x24380cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24380c0);
}

// XP2 pending 0x2606700
AdjustPlayerTerrainWorkImpassableModifier::AdjustPlayerTerrainWorkImpassableModifier() {
    /* XP2 assembly
    0x2606700: push   rbx
    0x2606701: mov    rbx,rdi
    0x2606704: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2606709: mov    rax,QWORD PTR [rip+0x1507fe0]        # 3b0e6f0 <vtable for GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier+0xb2888>
    0x2606710: add    rax,0x10
    0x2606714: mov    QWORD PTR [rbx],rax
    0x2606717: pop    rbx
    0x2606718: ret
    */
    xp2::unimplemented(0x2606700);
}

} // namespace xp2::GameEffects::Effects
