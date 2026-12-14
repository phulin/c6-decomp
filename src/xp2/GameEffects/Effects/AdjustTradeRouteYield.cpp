#include "xp2/GameEffects/Effects/AdjustTradeRouteYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2354a80
const char * AdjustTradeRouteYield::GetTypeName() {
    /* XP2 assembly
    0x2354a80: lea    rax,[rip+0xabe572]        # 2e12ff9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1549>
    0x2354a87: ret
    */
    xp2::unimplemented(0x2354a80);
}

// XP2 pending 0x2354a90
void AdjustTradeRouteYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2354a90: ret
    */
    xp2::unimplemented(0x2354a90);
}

// XP2 pending 0x2432ad0
AdjustTradeRouteYield::~AdjustTradeRouteYield() {
    /* XP2 assembly
    0x2432ad0: push   rbx
    0x2432ad1: mov    rbx,rdi
    0x2432ad4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432ad9: mov    rdi,rbx
    0x2432adc: pop    rbx
    0x2432add: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432ad0);
}

// XP2 pending 0x24ae510
AdjustTradeRouteYield::AdjustTradeRouteYield() {
    /* XP2 assembly
    0x24ae510: push   rbx
    0x24ae511: mov    rbx,rdi
    0x24ae514: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24ae519: mov    rax,QWORD PTR [rip+0x165aa50]        # 3b08f70 <vtable for GameEffects::Effects::AdjustTradeRouteYield+0xc76f8>
    0x24ae520: add    rax,0x10
    0x24ae524: mov    QWORD PTR [rbx],rax
    0x24ae527: add    rbx,0xc
    0x24ae52b: mov    rdi,rbx
    0x24ae52e: pop    rbx
    0x24ae52f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x24ae510);
}

} // namespace xp2::GameEffects::Effects
