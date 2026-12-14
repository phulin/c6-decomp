#include "xp2/GameEffects/Effects/AdjustWMDMaintenanceModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a9e70
const char * AdjustWMDMaintenanceModifier::GetTypeName() {
    /* XP2 assembly
    0x23a9e70: lea    rax,[rip+0xaf5131]        # 2e9efa8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9878>
    0x23a9e77: ret
    */
    xp2::unimplemented(0x23a9e70);
}

// XP2 pending 0x23a9e80
void AdjustWMDMaintenanceModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9e80: ret
    */
    xp2::unimplemented(0x23a9e80);
}

// XP2 pending 0x2436680
AdjustWMDMaintenanceModifier::~AdjustWMDMaintenanceModifier() {
    /* XP2 assembly
    0x2436680: push   rbx
    0x2436681: mov    rbx,rdi
    0x2436684: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436689: mov    rdi,rbx
    0x243668c: pop    rbx
    0x243668d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436680);
}

// XP2 pending 0x25973b0
AdjustWMDMaintenanceModifier::AdjustWMDMaintenanceModifier() {
    /* XP2 assembly
    0x25973b0: push   rbx
    0x25973b1: mov    rbx,rdi
    0x25973b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25973b9: mov    rax,QWORD PTR [rip+0x1574000]        # 3b0b3c0 <vtable for GameEffects::Effects::AdjustWMDMaintenanceModifier+0xb73c8>
    0x25973c0: add    rax,0x10
    0x25973c4: mov    QWORD PTR [rbx],rax
    0x25973c7: pop    rbx
    0x25973c8: ret
    */
    xp2::unimplemented(0x25973b0);
}

} // namespace xp2::GameEffects::Effects
