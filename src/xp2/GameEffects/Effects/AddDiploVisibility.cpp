#include "xp2/GameEffects/Effects/AddDiploVisibility.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2343bc0
const char * AddDiploVisibility::GetTypeName() {
    /* XP2 assembly
    0x2343bc0: lea    rax,[rip+0xb534da]        # 2e970a1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1971>
    0x2343bc7: ret
    */
    xp2::unimplemented(0x2343bc0);
}

// XP2 pending 0x2343bd0
void AddDiploVisibility::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2343bd0: ret
    */
    xp2::unimplemented(0x2343bd0);
}

// XP2 pending 0x2430e70
AddDiploVisibility::~AddDiploVisibility() {
    /* XP2 assembly
    0x2430e70: push   rbx
    0x2430e71: mov    rbx,rdi
    0x2430e74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430e79: mov    rdi,rbx
    0x2430e7c: pop    rbx
    0x2430e7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430e70);
}

// XP2 pending 0x2469550
AddDiploVisibility::AddDiploVisibility() {
    /* XP2 assembly
    0x2469550: push   rbx
    0x2469551: mov    rbx,rdi
    0x2469554: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2469559: mov    rax,QWORD PTR [rip+0x16a1458]        # 3b0a9b8 <vtable for GameEffects::Effects::AddDiploVisibility+0xd0f80>
    0x2469560: add    rax,0x10
    0x2469564: mov    QWORD PTR [rbx],rax
    0x2469567: pop    rbx
    0x2469568: ret
    */
    xp2::unimplemented(0x2469550);
}

} // namespace xp2::GameEffects::Effects
