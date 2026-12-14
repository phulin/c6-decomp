#include "xp2/GameEffects/Effects/AdjustImprovementValidTerrain.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d1bd0
const char * AdjustImprovementValidTerrain::GetTypeName() {
    /* XP2 assembly
    0x23d1bd0: lea    rax,[rip+0xad10ca]        # 2ea2ca1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd571>
    0x23d1bd7: ret
    */
    xp2::unimplemented(0x23d1bd0);
}

// XP2 pending 0x23d1be0
void AdjustImprovementValidTerrain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d1be0: ret
    */
    xp2::unimplemented(0x23d1be0);
}

// XP2 pending 0x2437b20
AdjustImprovementValidTerrain::~AdjustImprovementValidTerrain() {
    /* XP2 assembly
    0x2437b20: push   rbx
    0x2437b21: mov    rbx,rdi
    0x2437b24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437b29: mov    rdi,rbx
    0x2437b2c: pop    rbx
    0x2437b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437b20);
}

// XP2 pending 0x25f7930
AdjustImprovementValidTerrain::AdjustImprovementValidTerrain() {
    /* XP2 assembly
    0x25f7930: push   rbx
    0x25f7931: mov    rbx,rdi
    0x25f7934: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25f7939: mov    rax,QWORD PTR [rip+0x151ca18]        # 3b14358 <vtable for GameEffects::Effects::AdjustImprovementValidTerrain+0xba090>
    0x25f7940: add    rax,0x10
    0x25f7944: mov    QWORD PTR [rbx],rax
    0x25f7947: pop    rbx
    0x25f7948: ret
    */
    xp2::unimplemented(0x25f7930);
}

} // namespace xp2::GameEffects::Effects
