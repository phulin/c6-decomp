#include "xp2/GameEffects/Effects/AdjustCityAmenitiesFromGreatPeople.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2346100
const char * AdjustCityAmenitiesFromGreatPeople::GetTypeName() {
    /* XP2 assembly
    0x2346100: lea    rax,[rip+0xb51213]        # 2e9731a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1bea>
    0x2346107: ret
    */
    xp2::unimplemented(0x2346100);
}

// XP2 pending 0x2346110
void AdjustCityAmenitiesFromGreatPeople::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2346110: ret
    */
    xp2::unimplemented(0x2346110);
}

// XP2 pending 0x24311b0
AdjustCityAmenitiesFromGreatPeople::~AdjustCityAmenitiesFromGreatPeople() {
    /* XP2 assembly
    0x24311b0: push   rbx
    0x24311b1: mov    rbx,rdi
    0x24311b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24311b9: mov    rdi,rbx
    0x24311bc: pop    rbx
    0x24311bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24311b0);
}

// XP2 pending 0x24711e0
AdjustCityAmenitiesFromGreatPeople::AdjustCityAmenitiesFromGreatPeople() {
    /* XP2 assembly
    0x24711e0: push   rbx
    0x24711e1: mov    rbx,rdi
    0x24711e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24711e9: mov    rax,QWORD PTR [rip+0x1696b70]        # 3b07d60 <vtable for GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople+0xcd488>
    0x24711f0: add    rax,0x10
    0x24711f4: mov    QWORD PTR [rbx],rax
    0x24711f7: pop    rbx
    0x24711f8: ret
    */
    xp2::unimplemented(0x24711e0);
}

} // namespace xp2::GameEffects::Effects
