#include "xp2/GameEffects/Effects/AdjustUnitDiploVizCombatModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a9200
const char * AdjustUnitDiploVizCombatModifier::GetTypeName() {
    /* XP2 assembly
    0x23a9200: lea    rax,[rip+0xaf5c19]        # 2e9ee20 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x96f0>
    0x23a9207: ret
    */
    xp2::unimplemented(0x23a9200);
}

// XP2 pending 0x23a9210
void AdjustUnitDiploVizCombatModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9210: ret
    */
    xp2::unimplemented(0x23a9210);
}

// XP2 pending 0x2436500
AdjustUnitDiploVizCombatModifier::~AdjustUnitDiploVizCombatModifier() {
    /* XP2 assembly
    0x2436500: push   rbx
    0x2436501: mov    rbx,rdi
    0x2436504: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436509: mov    rdi,rbx
    0x243650c: pop    rbx
    0x243650d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436500);
}

// XP2 pending 0x2594320
AdjustUnitDiploVizCombatModifier::AdjustUnitDiploVizCombatModifier() {
    /* XP2 assembly
    0x2594320: push   rbx
    0x2594321: mov    rbx,rdi
    0x2594324: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2594329: mov    rax,QWORD PTR [rip+0x1573de0]        # 3b08110 <vtable for GameEffects::Effects::AdjustUnitDiploVizCombatModifier+0xb46a8>
    0x2594330: add    rax,0x10
    0x2594334: mov    QWORD PTR [rbx],rax
    0x2594337: pop    rbx
    0x2594338: ret
    */
    xp2::unimplemented(0x2594320);
}

} // namespace xp2::GameEffects::Effects
