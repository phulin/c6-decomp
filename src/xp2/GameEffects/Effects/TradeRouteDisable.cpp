#include "xp2/GameEffects/Effects/TradeRouteDisable.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23dd900
const char * TradeRouteDisable::GetTypeName() {
    /* XP2 assembly
    0x23dd900: lea    rax,[rip+0xac6d0c]        # 2ea4613 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeee3>
    0x23dd907: ret
    */
    xp2::unimplemented(0x23dd900);
}

// XP2 pending 0x23dd910
void TradeRouteDisable::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dd910: ret
    */
    xp2::unimplemented(0x23dd910);
}

// XP2 pending 0x2438c60
TradeRouteDisable::~TradeRouteDisable() {
    /* XP2 assembly
    0x2438c60: push   rbx
    0x2438c61: mov    rbx,rdi
    0x2438c64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438c69: mov    rdi,rbx
    0x2438c6c: pop    rbx
    0x2438c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438c60);
}

// XP2 pending 0x2621740
TradeRouteDisable::TradeRouteDisable() {
    /* XP2 assembly
    0x2621740: push   rbx
    0x2621741: mov    rbx,rdi
    0x2621744: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2621749: mov    rax,QWORD PTR [rip+0x14f1b48]        # 3b13298 <vtable for GameEffects::Effects::TradeRouteDisable+0xb4170>
    0x2621750: add    rax,0x10
    0x2621754: mov    QWORD PTR [rbx],rax
    0x2621757: pop    rbx
    0x2621758: ret
    */
    xp2::unimplemented(0x2621740);
}

} // namespace xp2::GameEffects::Effects
