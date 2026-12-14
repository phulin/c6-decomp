#include "xp2/GameEffects/Effects/AdjustTradeRouteYieldToOthers.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a8d40
const char * AdjustTradeRouteYieldToOthers::GetTypeName() {
    /* XP2 assembly
    0x23a8d40: lea    rax,[rip+0xa6a358]        # 2e1309f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x15ef>
    0x23a8d47: ret
    */
    xp2::unimplemented(0x23a8d40);
}

// XP2 pending 0x23a8d50
void AdjustTradeRouteYieldToOthers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a8d50: ret
    */
    xp2::unimplemented(0x23a8d50);
}

// XP2 pending 0x2436470
AdjustTradeRouteYieldToOthers::~AdjustTradeRouteYieldToOthers() {
    /* XP2 assembly
    0x2436470: push   rbx
    0x2436471: mov    rbx,rdi
    0x2436474: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436479: mov    rdi,rbx
    0x243647c: pop    rbx
    0x243647d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436470);
}

// XP2 pending 0x25932d0
AdjustTradeRouteYieldToOthers::AdjustTradeRouteYieldToOthers() {
    /* XP2 assembly
    0x25932d0: push   rbx
    0x25932d1: mov    rbx,rdi
    0x25932d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25932d9: mov    rax,QWORD PTR [rip+0x1585370]        # 3b18650 <vtable for GameEffects::Effects::AdjustTradeRouteYieldToOthers+0xc4db8>
    0x25932e0: add    rax,0x10
    0x25932e4: mov    QWORD PTR [rbx],rax
    0x25932e7: add    rbx,0xc
    0x25932eb: mov    rdi,rbx
    0x25932ee: pop    rbx
    0x25932ef: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x25932d0);
}

} // namespace xp2::GameEffects::Effects
