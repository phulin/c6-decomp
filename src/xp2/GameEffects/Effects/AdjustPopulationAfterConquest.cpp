#include "xp2/GameEffects/Effects/AdjustPopulationAfterConquest.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d60f0
const char * AdjustPopulationAfterConquest::GetTypeName() {
    /* XP2 assembly
    0x23d60f0: lea    rax,[rip+0xacd6e2]        # 2ea37d9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe0a9>
    0x23d60f7: ret
    */
    xp2::unimplemented(0x23d60f0);
}

// XP2 pending 0x23d6100
void AdjustPopulationAfterConquest::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6100: ret
    */
    xp2::unimplemented(0x23d6100);
}

// XP2 pending 0x24381c0
AdjustPopulationAfterConquest::~AdjustPopulationAfterConquest() {
    /* XP2 assembly
    0x24381c0: push   rbx
    0x24381c1: mov    rbx,rdi
    0x24381c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24381c9: mov    rdi,rbx
    0x24381cc: pop    rbx
    0x24381cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24381c0);
}

// XP2 pending 0x2609200
AdjustPopulationAfterConquest::AdjustPopulationAfterConquest() {
    /* XP2 assembly
    0x2609200: push   rbx
    0x2609201: mov    rbx,rdi
    0x2609204: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2609209: mov    rax,QWORD PTR [rip+0x1510ab0]        # 3b19cc0 <vtable for GameEffects::Effects::AdjustPopulationAfterConquest+0xbd958>
    0x2609210: add    rax,0x10
    0x2609214: mov    QWORD PTR [rbx],rax
    0x2609217: pop    rbx
    0x2609218: ret
    */
    xp2::unimplemented(0x2609200);
}

} // namespace xp2::GameEffects::Effects
