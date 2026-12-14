#include "xp2/GameEffects/Effects/GrantPlayerSpecificTechnology.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236c1f0
const char * GrantPlayerSpecificTechnology::GetTypeName() {
    /* XP2 assembly
    0x236c1f0: lea    rax,[rip+0xb2eedb]        # 2e9b0d2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x59a2>
    0x236c1f7: ret
    */
    xp2::unimplemented(0x236c1f0);
}

// XP2 pending 0x236c200
void GrantPlayerSpecificTechnology::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236c200: ret
    */
    xp2::unimplemented(0x236c200);
}

// XP2 pending 0x2434710
GrantPlayerSpecificTechnology::~GrantPlayerSpecificTechnology() {
    /* XP2 assembly
    0x2434710: push   rbx
    0x2434711: mov    rbx,rdi
    0x2434714: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434719: mov    rdi,rbx
    0x243471c: pop    rbx
    0x243471d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434710);
}

// XP2 pending 0x24eb770
GrantPlayerSpecificTechnology::GrantPlayerSpecificTechnology() {
    /* XP2 assembly
    0x24eb770: push   rbx
    0x24eb771: mov    rbx,rdi
    0x24eb774: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24eb779: mov    rax,QWORD PTR [rip+0x1633828]        # 3b1efa8 <vtable for GameEffects::Effects::GrantPlayerSpecificTechnology+0xd62e0>
    0x24eb780: add    rax,0x10
    0x24eb784: mov    QWORD PTR [rbx],rax
    0x24eb787: pop    rbx
    0x24eb788: ret
    */
    xp2::unimplemented(0x24eb770);
}

} // namespace xp2::GameEffects::Effects
