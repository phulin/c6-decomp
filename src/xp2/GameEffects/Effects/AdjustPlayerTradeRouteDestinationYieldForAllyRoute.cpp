#include "xp2/GameEffects/Effects/AdjustPlayerTradeRouteDestinationYieldForAllyRoute.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2350df0
const char * AdjustPlayerTradeRouteDestinationYieldForAllyRoute::GetTypeName() {
    /* XP2 assembly
    0x2350df0: lea    rax,[rip+0xac1e7e]        # 2e12c75 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x11c5>
    0x2350df7: ret
    */
    xp2::unimplemented(0x2350df0);
}

// XP2 pending 0x2350e00
void AdjustPlayerTradeRouteDestinationYieldForAllyRoute::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2350e00: ret
    */
    xp2::unimplemented(0x2350e00);
}

// XP2 pending 0x2432470
AdjustPlayerTradeRouteDestinationYieldForAllyRoute::~AdjustPlayerTradeRouteDestinationYieldForAllyRoute() {
    /* XP2 assembly
    0x2432470: push   rbx
    0x2432471: mov    rbx,rdi
    0x2432474: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432479: mov    rdi,rbx
    0x243247c: pop    rbx
    0x243247d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432470);
}

// XP2 pending 0x249eb10
AdjustPlayerTradeRouteDestinationYieldForAllyRoute::AdjustPlayerTradeRouteDestinationYieldForAllyRoute() {
    /* XP2 assembly
    0x249eb10: push   rbx
    0x249eb11: mov    rbx,rdi
    0x249eb14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249eb19: mov    rax,QWORD PTR [rip+0x167a670]        # 3b19190 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute+0xd9508>
    0x249eb20: add    rax,0x10
    0x249eb24: mov    QWORD PTR [rbx],rax
    0x249eb27: add    rbx,0xc
    0x249eb2b: mov    rdi,rbx
    0x249eb2e: pop    rbx
    0x249eb2f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x249eb10);
}

} // namespace xp2::GameEffects::Effects
