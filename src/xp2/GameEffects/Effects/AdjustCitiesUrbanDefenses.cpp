#include "xp2/GameEffects/Effects/AdjustCitiesUrbanDefenses.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23458e0
const char * AdjustCitiesUrbanDefenses::GetTypeName() {
    /* XP2 assembly
    0x23458e0: lea    rax,[rip+0xb519d0]        # 2e972b7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1b87>
    0x23458e7: ret
    */
    xp2::unimplemented(0x23458e0);
}

// XP2 pending 0x23458f0
void AdjustCitiesUrbanDefenses::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23458f0: ret
    */
    xp2::unimplemented(0x23458f0);
}

// XP2 pending 0x2431120
AdjustCitiesUrbanDefenses::~AdjustCitiesUrbanDefenses() {
    /* XP2 assembly
    0x2431120: push   rbx
    0x2431121: mov    rbx,rdi
    0x2431124: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431129: mov    rdi,rbx
    0x243112c: pop    rbx
    0x243112d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431120);
}

// XP2 pending 0x24701a0
AdjustCitiesUrbanDefenses::AdjustCitiesUrbanDefenses() {
    /* XP2 assembly
    0x24701a0: push   rbx
    0x24701a1: mov    rbx,rdi
    0x24701a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24701a9: mov    rax,QWORD PTR [rip+0x169d6c0]        # 3b0d870 <vtable for GameEffects::Effects::AdjustCitiesUrbanDefenses+0xd3178>
    0x24701b0: add    rax,0x10
    0x24701b4: mov    QWORD PTR [rbx],rax
    0x24701b7: pop    rbx
    0x24701b8: ret
    */
    xp2::unimplemented(0x24701a0);
}

} // namespace xp2::GameEffects::Effects
