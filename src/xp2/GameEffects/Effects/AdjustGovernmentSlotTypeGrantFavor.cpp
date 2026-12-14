#include "xp2/GameEffects/Effects/AdjustGovernmentSlotTypeGrantFavor.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d08f0
const char * AdjustGovernmentSlotTypeGrantFavor::GetTypeName() {
    /* XP2 assembly
    0x23d08f0: lea    rax,[rip+0xad2026]        # 2ea291d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd1ed>
    0x23d08f7: ret
    */
    xp2::unimplemented(0x23d08f0);
}

// XP2 pending 0x23d0900
void AdjustGovernmentSlotTypeGrantFavor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d0900: ret
    */
    xp2::unimplemented(0x23d0900);
}

// XP2 pending 0x2437970
AdjustGovernmentSlotTypeGrantFavor::~AdjustGovernmentSlotTypeGrantFavor() {
    /* XP2 assembly
    0x2437970: push   rbx
    0x2437971: mov    rbx,rdi
    0x2437974: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437979: mov    rdi,rbx
    0x243797c: pop    rbx
    0x243797d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437970);
}

// XP2 pending 0x25f35e0
AdjustGovernmentSlotTypeGrantFavor::AdjustGovernmentSlotTypeGrantFavor() {
    /* XP2 assembly
    0x25f35e0: push   rbx
    0x25f35e1: mov    rbx,rdi
    0x25f35e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f35e9: mov    rax,QWORD PTR [rip+0x151b980]        # 3b0ef70 <vtable for GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor+0xb5428>
    0x25f35f0: add    rax,0x10
    0x25f35f4: mov    QWORD PTR [rbx],rax
    0x25f35f7: pop    rbx
    0x25f35f8: ret
    */
    xp2::unimplemented(0x25f35e0);
}

} // namespace xp2::GameEffects::Effects
