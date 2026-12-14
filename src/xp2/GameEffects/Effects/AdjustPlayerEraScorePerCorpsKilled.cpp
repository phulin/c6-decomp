#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerCorpsKilled.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a6540
const char * AdjustPlayerEraScorePerCorpsKilled::GetTypeName() {
    /* XP2 assembly
    0x23a6540: lea    rax,[rip+0xaf815d]        # 2e9e6a4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8f74>
    0x23a6547: ret
    */
    xp2::unimplemented(0x23a6540);
}

// XP2 pending 0x23a6550
void AdjustPlayerEraScorePerCorpsKilled::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6550: ret
    */
    xp2::unimplemented(0x23a6550);
}

// XP2 pending 0x24360b0
AdjustPlayerEraScorePerCorpsKilled::~AdjustPlayerEraScorePerCorpsKilled() {
    /* XP2 assembly
    0x24360b0: push   rbx
    0x24360b1: mov    rbx,rdi
    0x24360b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24360b9: mov    rdi,rbx
    0x24360bc: pop    rbx
    0x24360bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24360b0);
}

// XP2 pending 0x2589070
AdjustPlayerEraScorePerCorpsKilled::AdjustPlayerEraScorePerCorpsKilled() {
    /* XP2 assembly
    0x2589070: push   rbx
    0x2589071: mov    rbx,rdi
    0x2589074: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2589079: mov    rax,QWORD PTR [rip+0x158d298]        # 3b16318 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled+0xc3d60>
    0x2589080: add    rax,0x10
    0x2589084: mov    QWORD PTR [rbx],rax
    0x2589087: pop    rbx
    0x2589088: ret
    */
    xp2::unimplemented(0x2589070);
}

} // namespace xp2::GameEffects::Effects
