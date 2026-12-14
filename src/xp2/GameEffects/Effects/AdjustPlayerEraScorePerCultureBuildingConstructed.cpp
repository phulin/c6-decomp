#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerCultureBuildingConstructed.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a6670
const char * AdjustPlayerEraScorePerCultureBuildingConstructed::GetTypeName() {
    /* XP2 assembly
    0x23a6670: lea    rax,[rip+0xaf805d]        # 2e9e6d4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8fa4>
    0x23a6677: ret
    */
    xp2::unimplemented(0x23a6670);
}

// XP2 pending 0x23a6680
void AdjustPlayerEraScorePerCultureBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6680: ret
    */
    xp2::unimplemented(0x23a6680);
}

// XP2 pending 0x24360d0
AdjustPlayerEraScorePerCultureBuildingConstructed::~AdjustPlayerEraScorePerCultureBuildingConstructed() {
    /* XP2 assembly
    0x24360d0: push   rbx
    0x24360d1: mov    rbx,rdi
    0x24360d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24360d9: mov    rdi,rbx
    0x24360dc: pop    rbx
    0x24360dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24360d0);
}

// XP2 pending 0x25895d0
AdjustPlayerEraScorePerCultureBuildingConstructed::AdjustPlayerEraScorePerCultureBuildingConstructed() {
    /* XP2 assembly
    0x25895d0: push   rbx
    0x25895d1: mov    rbx,rdi
    0x25895d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25895d9: mov    rax,QWORD PTR [rip+0x157d650]        # 3b06c30 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed+0xb45d8>
    0x25895e0: add    rax,0x10
    0x25895e4: mov    QWORD PTR [rbx],rax
    0x25895e7: pop    rbx
    0x25895e8: ret
    */
    xp2::unimplemented(0x25895d0);
}

} // namespace xp2::GameEffects::Effects
