#include "xp2/GameEffects/Effects/GrantPlayerRandomTechnology.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236bdc0
const char * GrantPlayerRandomTechnology::GetTypeName() {
    /* XP2 assembly
    0x236bdc0: lea    rax,[rip+0xb2f25f]        # 2e9b026 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x58f6>
    0x236bdc7: ret
    */
    xp2::unimplemented(0x236bdc0);
}

// XP2 pending 0x236bdd0
void GrantPlayerRandomTechnology::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236bdd0: ret
    */
    xp2::unimplemented(0x236bdd0);
}

// XP2 pending 0x24346d0
GrantPlayerRandomTechnology::~GrantPlayerRandomTechnology() {
    /* XP2 assembly
    0x24346d0: push   rbx
    0x24346d1: mov    rbx,rdi
    0x24346d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24346d9: mov    rdi,rbx
    0x24346dc: pop    rbx
    0x24346dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24346d0);
}

// XP2 pending 0x24ea730
GrantPlayerRandomTechnology::GrantPlayerRandomTechnology() {
    /* XP2 assembly
    0x24ea730: push   rbx
    0x24ea731: mov    rbx,rdi
    0x24ea734: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x24ea739: mov    rax,QWORD PTR [rip+0x162fe60]        # 3b1a5a0 <vtable for GameEffects::Effects::GrantPlayerRandomTechnology+0xd1a88>
    0x24ea740: add    rax,0x10
    0x24ea744: mov    QWORD PTR [rbx],rax
    0x24ea747: pop    rbx
    0x24ea748: ret
    */
    xp2::unimplemented(0x24ea730);
}

} // namespace xp2::GameEffects::Effects
