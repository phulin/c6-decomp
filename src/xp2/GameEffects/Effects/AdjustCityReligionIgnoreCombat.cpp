#include "xp2/GameEffects/Effects/AdjustCityReligionIgnoreCombat.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a3560
const char * AdjustCityReligionIgnoreCombat::GetTypeName() {
    /* XP2 assembly
    0x23a3560: lea    rax,[rip+0xafa9e1]        # 2e9df48 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8818>
    0x23a3567: ret
    */
    xp2::unimplemented(0x23a3560);
}

// XP2 pending 0x23a3570
void AdjustCityReligionIgnoreCombat::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3570: ret
    */
    xp2::unimplemented(0x23a3570);
}

// XP2 pending 0x2435b90
AdjustCityReligionIgnoreCombat::~AdjustCityReligionIgnoreCombat() {
    /* XP2 assembly
    0x2435b90: push   rbx
    0x2435b91: mov    rbx,rdi
    0x2435b94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435b99: mov    rdi,rbx
    0x2435b9c: pop    rbx
    0x2435b9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435b90);
}

// XP2 pending 0x257c2d0
AdjustCityReligionIgnoreCombat::AdjustCityReligionIgnoreCombat() {
    /* XP2 assembly
    0x257c2d0: push   rbx
    0x257c2d1: mov    rbx,rdi
    0x257c2d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257c2d9: mov    rax,QWORD PTR [rip+0x15a27c8]        # 3b1eaa8 <vtable for GameEffects::Effects::AdjustCityReligionIgnoreCombat+0xcdcb0>
    0x257c2e0: add    rax,0x10
    0x257c2e4: mov    QWORD PTR [rbx],rax
    0x257c2e7: pop    rbx
    0x257c2e8: ret
    */
    xp2::unimplemented(0x257c2d0);
}

} // namespace xp2::GameEffects::Effects
