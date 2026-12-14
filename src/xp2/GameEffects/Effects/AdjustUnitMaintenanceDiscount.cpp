#include "xp2/GameEffects/Effects/AdjustUnitMaintenanceDiscount.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2359520
const char * AdjustUnitMaintenanceDiscount::GetTypeName() {
    /* XP2 assembly
    0x2359520: lea    rax,[rip+0xab9eda]        # 2e13401 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1951>
    0x2359527: ret
    */
    xp2::unimplemented(0x2359520);
}

// XP2 pending 0x2359530
void AdjustUnitMaintenanceDiscount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359530: ret
    */
    xp2::unimplemented(0x2359530);
}

// XP2 pending 0x24332b0
AdjustUnitMaintenanceDiscount::~AdjustUnitMaintenanceDiscount() {
    /* XP2 assembly
    0x24332b0: push   rbx
    0x24332b1: mov    rbx,rdi
    0x24332b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24332b9: mov    rdi,rbx
    0x24332bc: pop    rbx
    0x24332bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24332b0);
}

// XP2 pending 0x24c08c0
AdjustUnitMaintenanceDiscount::AdjustUnitMaintenanceDiscount() {
    /* XP2 assembly
    0x24c08c0: push   rbx
    0x24c08c1: mov    rbx,rdi
    0x24c08c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24c08c9: mov    rax,QWORD PTR [rip+0x164b560]        # 3b0be30 <vtable for GameEffects::Effects::AdjustUnitMaintenanceDiscount+0xc83f8>
    0x24c08d0: add    rax,0x10
    0x24c08d4: mov    QWORD PTR [rbx],rax
    0x24c08d7: pop    rbx
    0x24c08d8: ret
    */
    xp2::unimplemented(0x24c08c0);
}

} // namespace xp2::GameEffects::Effects
