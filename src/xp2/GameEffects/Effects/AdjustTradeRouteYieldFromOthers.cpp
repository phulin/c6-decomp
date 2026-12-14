#include "xp2/GameEffects/Effects/AdjustTradeRouteYieldFromOthers.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2354f60
const char * AdjustTradeRouteYieldFromOthers::GetTypeName() {
    /* XP2 assembly
    0x2354f60: lea    rax,[rip+0xb43a0e]        # 2e98975 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3245>
    0x2354f67: ret
    */
    xp2::unimplemented(0x2354f60);
}

// XP2 pending 0x2354f70
void AdjustTradeRouteYieldFromOthers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2354f70: ret
    */
    xp2::unimplemented(0x2354f70);
}

// XP2 pending 0x2432b30
AdjustTradeRouteYieldFromOthers::~AdjustTradeRouteYieldFromOthers() {
    /* XP2 assembly
    0x2432b30: push   rbx
    0x2432b31: mov    rbx,rdi
    0x2432b34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432b39: mov    rdi,rbx
    0x2432b3c: pop    rbx
    0x2432b3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432b30);
}

// XP2 pending 0x24af610
AdjustTradeRouteYieldFromOthers::AdjustTradeRouteYieldFromOthers() {
    /* XP2 assembly
    0x24af610: push   rbx
    0x24af611: mov    rbx,rdi
    0x24af614: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24af619: mov    rax,QWORD PTR [rip+0x1658ac0]        # 3b080e0 <vtable for GameEffects::Effects::AdjustTradeRouteYieldFromOthers+0xc6688>
    0x24af620: add    rax,0x10
    0x24af624: mov    QWORD PTR [rbx],rax
    0x24af627: add    rbx,0xc
    0x24af62b: mov    rdi,rbx
    0x24af62e: pop    rbx
    0x24af62f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x24af610);
}

} // namespace xp2::GameEffects::Effects
