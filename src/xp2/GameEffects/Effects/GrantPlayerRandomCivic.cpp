#include "xp2/GameEffects/Effects/GrantPlayerRandomCivic.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236bcd0
const char * GrantPlayerRandomCivic::GetTypeName() {
    /* XP2 assembly
    0x236bcd0: lea    rax,[rip+0xb2f32e]        # 2e9b005 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x58d5>
    0x236bcd7: ret
    */
    xp2::unimplemented(0x236bcd0);
}

// XP2 pending 0x236bce0
void GrantPlayerRandomCivic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236bce0: ret
    */
    xp2::unimplemented(0x236bce0);
}

// XP2 pending 0x24346b0
GrantPlayerRandomCivic::~GrantPlayerRandomCivic() {
    /* XP2 assembly
    0x24346b0: push   rbx
    0x24346b1: mov    rbx,rdi
    0x24346b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24346b9: mov    rdi,rbx
    0x24346bc: pop    rbx
    0x24346bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24346b0);
}

// XP2 pending 0x24ea1d0
GrantPlayerRandomCivic::GrantPlayerRandomCivic() {
    /* XP2 assembly
    0x24ea1d0: push   rbx
    0x24ea1d1: mov    rbx,rdi
    0x24ea1d4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x24ea1d9: mov    rax,QWORD PTR [rip+0x162d358]        # 3b17538 <vtable for GameEffects::Effects::GrantPlayerRandomCivic+0xceab0>
    0x24ea1e0: add    rax,0x10
    0x24ea1e4: mov    QWORD PTR [rbx],rax
    0x24ea1e7: pop    rbx
    0x24ea1e8: ret
    */
    xp2::unimplemented(0x24ea1d0);
}

} // namespace xp2::GameEffects::Effects
