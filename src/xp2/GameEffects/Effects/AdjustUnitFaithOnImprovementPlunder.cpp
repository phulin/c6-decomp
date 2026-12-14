#include "xp2/GameEffects/Effects/AdjustUnitFaithOnImprovementPlunder.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a9510
const char * AdjustUnitFaithOnImprovementPlunder::GetTypeName() {
    /* XP2 assembly
    0x23a9510: lea    rax,[rip+0xaf597c]        # 2e9ee93 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9763>
    0x23a9517: ret
    */
    xp2::unimplemented(0x23a9510);
}

// XP2 pending 0x23a9520
void AdjustUnitFaithOnImprovementPlunder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9520: ret
    */
    xp2::unimplemented(0x23a9520);
}

// XP2 pending 0x2436560
AdjustUnitFaithOnImprovementPlunder::~AdjustUnitFaithOnImprovementPlunder() {
    /* XP2 assembly
    0x2436560: push   rbx
    0x2436561: mov    rbx,rdi
    0x2436564: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436569: mov    rdi,rbx
    0x243656c: pop    rbx
    0x243656d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436560);
}

// XP2 pending 0x2595340
AdjustUnitFaithOnImprovementPlunder::AdjustUnitFaithOnImprovementPlunder() {
    /* XP2 assembly
    0x2595340: push   rbx
    0x2595341: mov    rbx,rdi
    0x2595344: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2595349: mov    rax,QWORD PTR [rip+0x1573810]        # 3b08b60 <vtable for GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder+0xb4f18>
    0x2595350: add    rax,0x10
    0x2595354: mov    QWORD PTR [rbx],rax
    0x2595357: pop    rbx
    0x2595358: ret
    */
    xp2::unimplemented(0x2595340);
}

} // namespace xp2::GameEffects::Effects
