#include "xp2/GameEffects/Effects/AdjustAdditionalPillaging.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cccc0
const char * AdjustAdditionalPillaging::GetTypeName() {
    /* XP2 assembly
    0x23cccc0: lea    rax,[rip+0xad5285]        # 2ea1f4c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc81c>
    0x23cccc7: ret
    */
    xp2::unimplemented(0x23cccc0);
}

// XP2 pending 0x23cccd0
void AdjustAdditionalPillaging::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cccd0: ret
    */
    xp2::unimplemented(0x23cccd0);
}

// XP2 pending 0x2437300
AdjustAdditionalPillaging::~AdjustAdditionalPillaging() {
    /* XP2 assembly
    0x2437300: push   rbx
    0x2437301: mov    rbx,rdi
    0x2437304: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437309: mov    rdi,rbx
    0x243730c: pop    rbx
    0x243730d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437300);
}

// XP2 pending 0x25e2900
AdjustAdditionalPillaging::AdjustAdditionalPillaging() {
    /* XP2 assembly
    0x25e2900: push   rbx
    0x25e2901: mov    rbx,rdi
    0x25e2904: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e2909: mov    rax,QWORD PTR [rip+0x1527b68]        # 3b0a478 <vtable for GameEffects::Effects::AdjustAdditionalPillaging+0xb2840>
    0x25e2910: add    rax,0x10
    0x25e2914: mov    QWORD PTR [rbx],rax
    0x25e2917: pop    rbx
    0x25e2918: ret
    */
    xp2::unimplemented(0x25e2900);
}

} // namespace xp2::GameEffects::Effects
