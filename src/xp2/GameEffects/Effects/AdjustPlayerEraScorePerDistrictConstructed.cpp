#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerDistrictConstructed.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a6a00
const char * AdjustPlayerEraScorePerDistrictConstructed::GetTypeName() {
    /* XP2 assembly
    0x23a6a00: lea    rax,[rip+0xaf7d6e]        # 2e9e775 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9045>
    0x23a6a07: ret
    */
    xp2::unimplemented(0x23a6a00);
}

// XP2 pending 0x23a6a10
void AdjustPlayerEraScorePerDistrictConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6a10: ret
    */
    xp2::unimplemented(0x23a6a10);
}

// XP2 pending 0x2436130
AdjustPlayerEraScorePerDistrictConstructed::~AdjustPlayerEraScorePerDistrictConstructed() {
    /* XP2 assembly
    0x2436130: push   rbx
    0x2436131: mov    rbx,rdi
    0x2436134: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436139: mov    rdi,rbx
    0x243613c: pop    rbx
    0x243613d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436130);
}

// XP2 pending 0x258a5f0
AdjustPlayerEraScorePerDistrictConstructed::AdjustPlayerEraScorePerDistrictConstructed() {
    /* XP2 assembly
    0x258a5f0: push   rbx
    0x258a5f1: mov    rbx,rdi
    0x258a5f4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258a5f9: mov    rax,QWORD PTR [rip+0x158c3b8]        # 3b169b8 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed+0xc4180>
    0x258a600: add    rax,0x10
    0x258a604: mov    QWORD PTR [rbx],rax
    0x258a607: pop    rbx
    0x258a608: ret
    */
    xp2::unimplemented(0x258a5f0);
}

} // namespace xp2::GameEffects::Effects
