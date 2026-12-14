#include "xp2/GameEffects/Effects/GrantYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236ebd0
const char * GrantYield::GetTypeName() {
    /* XP2 assembly
    0x236ebd0: lea    rax,[rip+0xaa4f33]        # 2e13b0a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x205a>
    0x236ebd7: ret
    */
    xp2::unimplemented(0x236ebd0);
}

// XP2 pending 0x236ebe0
void GrantYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236ebe0: ret
    */
    xp2::unimplemented(0x236ebe0);
}

// XP2 pending 0x2434a30
GrantYield::~GrantYield() {
    /* XP2 assembly
    0x2434a30: push   rbx
    0x2434a31: mov    rbx,rdi
    0x2434a34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434a39: mov    rdi,rbx
    0x2434a3c: pop    rbx
    0x2434a3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434a30);
}

// XP2 pending 0x24f2550
GrantYield::GrantYield() {
    /* XP2 assembly
    0x24f2550: push   rbx
    0x24f2551: mov    rbx,rdi
    0x24f2554: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f2559: mov    rax,QWORD PTR [rip+0x1625a80]        # 3b17fe0 <vtable for GameEffects::Effects::GrantYield+0xce6b8>
    0x24f2560: add    rax,0x10
    0x24f2564: mov    QWORD PTR [rbx],rax
    0x24f2567: pop    rbx
    0x24f2568: ret
    */
    xp2::unimplemented(0x24f2550);
}

} // namespace xp2::GameEffects::Effects
