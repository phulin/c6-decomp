#include "xp2/GameEffects/Effects/AdjustTradeRouteCapacityOnMeeting.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23548b0
const char * AdjustTradeRouteCapacityOnMeeting::GetTypeName() {
    /* XP2 assembly
    0x23548b0: lea    rax,[rip+0xb44052]        # 2e98909 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x31d9>
    0x23548b7: ret
    */
    xp2::unimplemented(0x23548b0);
}

// XP2 pending 0x23548c0
void AdjustTradeRouteCapacityOnMeeting::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23548c0: ret
    */
    xp2::unimplemented(0x23548c0);
}

// XP2 pending 0x2432a90
AdjustTradeRouteCapacityOnMeeting::~AdjustTradeRouteCapacityOnMeeting() {
    /* XP2 assembly
    0x2432a90: push   rbx
    0x2432a91: mov    rbx,rdi
    0x2432a94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432a99: mov    rdi,rbx
    0x2432a9c: pop    rbx
    0x2432a9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432a90);
}

// XP2 pending 0x24ada20
AdjustTradeRouteCapacityOnMeeting::AdjustTradeRouteCapacityOnMeeting() {
    /* XP2 assembly
    0x24ada20: push   rbx
    0x24ada21: mov    rbx,rdi
    0x24ada24: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24ada29: mov    rax,QWORD PTR [rip+0x165d878]        # 3b0b2a8 <vtable for GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting+0xc9b70>
    0x24ada30: add    rax,0x10
    0x24ada34: mov    QWORD PTR [rbx],rax
    0x24ada37: pop    rbx
    0x24ada38: ret
    */
    xp2::unimplemented(0x24ada20);
}

} // namespace xp2::GameEffects::Effects
