#include "xp2/GameEffects/Effects/AdjustPlayerMaxWarmongerPercent.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234f420
const char * AdjustPlayerMaxWarmongerPercent::GetTypeName() {
    /* XP2 assembly
    0x234f420: lea    rax,[rip+0xb48d22]        # 2e98149 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2a19>
    0x234f427: ret
    */
    xp2::unimplemented(0x234f420);
}

// XP2 pending 0x234f430
void AdjustPlayerMaxWarmongerPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f430: ret
    */
    xp2::unimplemented(0x234f430);
}

// XP2 pending 0x24321f0
AdjustPlayerMaxWarmongerPercent::~AdjustPlayerMaxWarmongerPercent() {
    /* XP2 assembly
    0x24321f0: push   rbx
    0x24321f1: mov    rbx,rdi
    0x24321f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24321f9: mov    rdi,rbx
    0x24321fc: pop    rbx
    0x24321fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24321f0);
}

// XP2 pending 0x2498840
AdjustPlayerMaxWarmongerPercent::AdjustPlayerMaxWarmongerPercent() {
    /* XP2 assembly
    0x2498840: push   rbx
    0x2498841: mov    rbx,rdi
    0x2498844: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2498849: mov    rax,QWORD PTR [rip+0x1688f38]        # 3b21788 <vtable for GameEffects::Effects::AdjustPlayerMaxWarmongerPercent+0xe2630>
    0x2498850: add    rax,0x10
    0x2498854: mov    QWORD PTR [rbx],rax
    0x2498857: pop    rbx
    0x2498858: ret
    */
    xp2::unimplemented(0x2498840);
}

} // namespace xp2::GameEffects::Effects
