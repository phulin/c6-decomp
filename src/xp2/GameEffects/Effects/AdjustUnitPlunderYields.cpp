#include "xp2/GameEffects/Effects/AdjustUnitPlunderYields.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235a050
const char * AdjustUnitPlunderYields::GetTypeName() {
    /* XP2 assembly
    0x235a050: lea    rax,[rip+0xb3f2c9]        # 2e99320 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3bf0>
    0x235a057: ret
    */
    xp2::unimplemented(0x235a050);
}

// XP2 pending 0x235a060
void AdjustUnitPlunderYields::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235a060: ret
    */
    xp2::unimplemented(0x235a060);
}

// XP2 pending 0x24334b0
AdjustUnitPlunderYields::~AdjustUnitPlunderYields() {
    /* XP2 assembly
    0x24334b0: push   rbx
    0x24334b1: mov    rbx,rdi
    0x24334b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24334b9: mov    rdi,rbx
    0x24334bc: pop    rbx
    0x24334bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24334b0);
}

// XP2 pending 0x24c4ea0
AdjustUnitPlunderYields::AdjustUnitPlunderYields() {
    /* XP2 assembly
    0x24c4ea0: push   rbx
    0x24c4ea1: mov    rbx,rdi
    0x24c4ea4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c4ea9: mov    rax,QWORD PTR [rip+0x1641c98]        # 3b06b48 <vtable for GameEffects::Effects::AdjustUnitPlunderYields+0xc28f0>
    0x24c4eb0: add    rax,0x10
    0x24c4eb4: mov    QWORD PTR [rbx],rax
    0x24c4eb7: pop    rbx
    0x24c4eb8: ret
    */
    xp2::unimplemented(0x24c4ea0);
}

} // namespace xp2::GameEffects::Effects
