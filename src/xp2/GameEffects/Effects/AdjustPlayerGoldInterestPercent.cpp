#include "xp2/GameEffects/Effects/AdjustPlayerGoldInterestPercent.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234ea80
const char * AdjustPlayerGoldInterestPercent::GetTypeName() {
    /* XP2 assembly
    0x234ea80: lea    rax,[rip+0xb49561]        # 2e97fe8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b8>
    0x234ea87: ret
    */
    xp2::unimplemented(0x234ea80);
}

// XP2 pending 0x234ea90
void AdjustPlayerGoldInterestPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234ea90: ret
    */
    xp2::unimplemented(0x234ea90);
}

// XP2 pending 0x24320e0
AdjustPlayerGoldInterestPercent::~AdjustPlayerGoldInterestPercent() {
    /* XP2 assembly
    0x24320e0: push   rbx
    0x24320e1: mov    rbx,rdi
    0x24320e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24320e9: mov    rdi,rbx
    0x24320ec: pop    rbx
    0x24320ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24320e0);
}

// XP2 pending 0x24961f0
AdjustPlayerGoldInterestPercent::AdjustPlayerGoldInterestPercent() {
    /* XP2 assembly
    0x24961f0: push   rbx
    0x24961f1: mov    rbx,rdi
    0x24961f4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24961f9: mov    rax,QWORD PTR [rip+0x16719e0]        # 3b07be0 <vtable for GameEffects::Effects::AdjustPlayerGoldInterestPercent+0xc8ee8>
    0x2496200: add    rax,0x10
    0x2496204: mov    QWORD PTR [rbx],rax
    0x2496207: add    rbx,0x8
    0x249620b: mov    rdi,rbx
    0x249620e: pop    rbx
    0x249620f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x24961f0);
}

} // namespace xp2::GameEffects::Effects
