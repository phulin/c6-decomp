#include "xp2/GameEffects/Effects/AdjustCitiesFreshWaterBonus.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2345810
const char * AdjustCitiesFreshWaterBonus::GetTypeName() {
    /* XP2 assembly
    0x2345810: lea    rax,[rip+0xb51a69]        # 2e97280 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1b50>
    0x2345817: ret
    */
    xp2::unimplemented(0x2345810);
}

// XP2 pending 0x2345820
void AdjustCitiesFreshWaterBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2345820: ret
    */
    xp2::unimplemented(0x2345820);
}

// XP2 pending 0x2431100
AdjustCitiesFreshWaterBonus::~AdjustCitiesFreshWaterBonus() {
    /* XP2 assembly
    0x2431100: push   rbx
    0x2431101: mov    rbx,rdi
    0x2431104: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431109: mov    rdi,rbx
    0x243110c: pop    rbx
    0x243110d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431100);
}

// XP2 pending 0x246fc40
AdjustCitiesFreshWaterBonus::AdjustCitiesFreshWaterBonus() {
    /* XP2 assembly
    0x246fc40: push   rbx
    0x246fc41: mov    rbx,rdi
    0x246fc44: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x246fc49: mov    rax,QWORD PTR [rip+0x169e4d8]        # 3b0e128 <vtable for GameEffects::Effects::AdjustCitiesFreshWaterBonus+0xd3ad0>
    0x246fc50: add    rax,0x10
    0x246fc54: mov    QWORD PTR [rbx],rax
    0x246fc57: pop    rbx
    0x246fc58: ret
    */
    xp2::unimplemented(0x246fc40);
}

} // namespace xp2::GameEffects::Effects
