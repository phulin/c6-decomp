#include "xp2/GameEffects/Effects/AdoptAllyFoundedReligions.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235ced0
const char * AdoptAllyFoundedReligions::GetTypeName() {
    /* XP2 assembly
    0x235ced0: lea    rax,[rip+0xb3c867]        # 2e9973e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x400e>
    0x235ced7: ret
    */
    xp2::unimplemented(0x235ced0);
}

// XP2 pending 0x235cee0
void AdoptAllyFoundedReligions::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235cee0: ret
    */
    xp2::unimplemented(0x235cee0);
}

// XP2 pending 0x2433940
AdoptAllyFoundedReligions::~AdoptAllyFoundedReligions() {
    /* XP2 assembly
    0x2433940: push   rbx
    0x2433941: mov    rbx,rdi
    0x2433944: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433949: mov    rdi,rbx
    0x243394c: pop    rbx
    0x243394d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433940);
}

// XP2 pending 0x24cebe0
AdoptAllyFoundedReligions::AdoptAllyFoundedReligions() {
    /* XP2 assembly
    0x24cebe0: push   rbx
    0x24cebe1: mov    rbx,rdi
    0x24cebe4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24cebe9: mov    rax,QWORD PTR [rip+0x1644f90]        # 3b13b80 <vtable for GameEffects::Effects::AdoptAllyFoundedReligions+0xce718>
    0x24cebf0: add    rax,0x10
    0x24cebf4: mov    QWORD PTR [rbx],rax
    0x24cebf7: pop    rbx
    0x24cebf8: ret
    */
    xp2::unimplemented(0x24cebe0);
}

} // namespace xp2::GameEffects::Effects
