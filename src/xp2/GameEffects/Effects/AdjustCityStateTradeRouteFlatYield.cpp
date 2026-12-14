#include "xp2/GameEffects/Effects/AdjustCityStateTradeRouteFlatYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2347d90
const char * AdjustCityStateTradeRouteFlatYield::GetTypeName() {
    /* XP2 assembly
    0x2347d90: lea    rax,[rip+0xb4f78c]        # 2e97523 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1df3>
    0x2347d97: ret
    */
    xp2::unimplemented(0x2347d90);
}

// XP2 pending 0x2347da0
void AdjustCityStateTradeRouteFlatYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347da0: ret
    */
    xp2::unimplemented(0x2347da0);
}

// XP2 pending 0x24314e0
AdjustCityStateTradeRouteFlatYield::~AdjustCityStateTradeRouteFlatYield() {
    /* XP2 assembly
    0x24314e0: push   rbx
    0x24314e1: mov    rbx,rdi
    0x24314e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24314e9: mov    rdi,rbx
    0x24314ec: pop    rbx
    0x24314ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24314e0);
}

// XP2 pending 0x24794b0
AdjustCityStateTradeRouteFlatYield::AdjustCityStateTradeRouteFlatYield() {
    /* XP2 assembly
    0x24794b0: push   rbx
    0x24794b1: mov    rbx,rdi
    0x24794b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24794b9: mov    rax,QWORD PTR [rip+0x169aa38]        # 3b13ef8 <vtable for GameEffects::Effects::AdjustCityStateTradeRouteFlatYield+0xd8720>
    0x24794c0: add    rax,0x10
    0x24794c4: mov    QWORD PTR [rbx],rax
    0x24794c7: pop    rbx
    0x24794c8: ret
    */
    xp2::unimplemented(0x24794b0);
}

} // namespace xp2::GameEffects::Effects
