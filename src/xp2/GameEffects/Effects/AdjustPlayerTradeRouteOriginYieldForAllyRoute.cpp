#include "xp2/GameEffects/Effects/AdjustPlayerTradeRouteOriginYieldForAllyRoute.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23510f0
const char * AdjustPlayerTradeRouteOriginYieldForAllyRoute::GetTypeName() {
    /* XP2 assembly
    0x23510f0: lea    rax,[rip+0xac1bc0]        # 2e12cb7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1207>
    0x23510f7: ret
    */
    xp2::unimplemented(0x23510f0);
}

// XP2 pending 0x2351100
void AdjustPlayerTradeRouteOriginYieldForAllyRoute::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351100: ret
    */
    xp2::unimplemented(0x2351100);
}

// XP2 pending 0x24324b0
AdjustPlayerTradeRouteOriginYieldForAllyRoute::~AdjustPlayerTradeRouteOriginYieldForAllyRoute() {
    /* XP2 assembly
    0x24324b0: push   rbx
    0x24324b1: mov    rbx,rdi
    0x24324b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24324b9: mov    rdi,rbx
    0x24324bc: pop    rbx
    0x24324bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24324b0);
}

// XP2 pending 0x249f650
AdjustPlayerTradeRouteOriginYieldForAllyRoute::AdjustPlayerTradeRouteOriginYieldForAllyRoute() {
    /* XP2 assembly
    0x249f650: push   rbx
    0x249f651: mov    rbx,rdi
    0x249f654: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249f659: mov    rax,QWORD PTR [rip+0x167caf0]        # 3b1c150 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute+0xdc388>
    0x249f660: add    rax,0x10
    0x249f664: mov    QWORD PTR [rbx],rax
    0x249f667: add    rbx,0xc
    0x249f66b: mov    rdi,rbx
    0x249f66e: pop    rbx
    0x249f66f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x249f650);
}

} // namespace xp2::GameEffects::Effects
