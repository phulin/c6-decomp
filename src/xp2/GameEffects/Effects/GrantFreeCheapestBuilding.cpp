#include "xp2/GameEffects/Effects/GrantFreeCheapestBuilding.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236a420
const char * GrantFreeCheapestBuilding::GetTypeName() {
    /* XP2 assembly
    0x236a420: lea    rax,[rip+0xb30a93]        # 2e9aeba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x578a>
    0x236a427: ret
    */
    xp2::unimplemented(0x236a420);
}

// XP2 pending 0x236a430
void GrantFreeCheapestBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236a430: ret
    */
    xp2::unimplemented(0x236a430);
}

// XP2 pending 0x2434490
GrantFreeCheapestBuilding::~GrantFreeCheapestBuilding() {
    /* XP2 assembly
    0x2434490: push   rbx
    0x2434491: mov    rbx,rdi
    0x2434494: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434499: mov    rdi,rbx
    0x243449c: pop    rbx
    0x243449d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434490);
}

// XP2 pending 0x24e5480
GrantFreeCheapestBuilding::GrantFreeCheapestBuilding() {
    /* XP2 assembly
    0x24e5480: push   rbx
    0x24e5481: mov    rbx,rdi
    0x24e5484: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e5489: mov    rax,QWORD PTR [rip+0x1630eb0]        # 3b16340 <vtable for GameEffects::Effects::GrantFreeCheapestBuilding+0xce168>
    0x24e5490: add    rax,0x10
    0x24e5494: mov    QWORD PTR [rbx],rax
    0x24e5497: pop    rbx
    0x24e5498: ret
    */
    xp2::unimplemented(0x24e5480);
}

} // namespace xp2::GameEffects::Effects
