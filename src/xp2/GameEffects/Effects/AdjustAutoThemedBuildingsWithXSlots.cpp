#include "xp2/GameEffects/Effects/AdjustAutoThemedBuildingsWithXSlots.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cdce0
const char * AdjustAutoThemedBuildingsWithXSlots::GetTypeName() {
    /* XP2 assembly
    0x23cdce0: lea    rax,[rip+0xad4429]        # 2ea2110 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc9e0>
    0x23cdce7: ret
    */
    xp2::unimplemented(0x23cdce0);
}

// XP2 pending 0x23cdcf0
void AdjustAutoThemedBuildingsWithXSlots::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cdcf0: ret
    */
    xp2::unimplemented(0x23cdcf0);
}

// XP2 pending 0x2437490
AdjustAutoThemedBuildingsWithXSlots::~AdjustAutoThemedBuildingsWithXSlots() {
    /* XP2 assembly
    0x2437490: push   rbx
    0x2437491: mov    rbx,rdi
    0x2437494: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437499: mov    rdi,rbx
    0x243749c: pop    rbx
    0x243749d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437490);
}

// XP2 pending 0x25e6450
AdjustAutoThemedBuildingsWithXSlots::AdjustAutoThemedBuildingsWithXSlots() {
    /* XP2 assembly
    0x25e6450: push   rbx
    0x25e6451: mov    rbx,rdi
    0x25e6454: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e6459: mov    rax,QWORD PTR [rip+0x1522d98]        # 3b091f8 <vtable for GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots+0xb0ef0>
    0x25e6460: add    rax,0x10
    0x25e6464: mov    QWORD PTR [rbx],rax
    0x25e6467: pop    rbx
    0x25e6468: ret
    */
    xp2::unimplemented(0x25e6450);
}

} // namespace xp2::GameEffects::Effects
