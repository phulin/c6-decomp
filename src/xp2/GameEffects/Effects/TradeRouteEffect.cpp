#include "xp2/GameEffects/Effects/TradeRouteEffect.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23af6b0
bool TradeRouteEffect::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23af6b0: mov    al,0x1
    0x23af6b2: ret
    */
    xp2::unimplemented(0x23af6b0);
}

// XP2 pending 0x2436f10
TradeRouteEffect::~TradeRouteEffect() {
    /* XP2 assembly
    0x2436f10: ud2
    */
    xp2::unimplemented(0x2436f10);
}

// XP2 pending 0x2592790
TradeRouteEffect::TradeRouteEffect() {
    /* XP2 assembly
    0x2592790: push   rbx
    0x2592791: mov    rbx,rdi
    0x2592794: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2592799: mov    rax,QWORD PTR [rip+0x15774d0]        # 3b09c70 <vtable for GameEffects::Effects::TradeRouteEffect+0xb4378>
    0x25927a0: add    rax,0x10
    0x25927a4: mov    QWORD PTR [rbx],rax
    0x25927a7: pop    rbx
    0x25927a8: ret
    */
    xp2::unimplemented(0x2592790);
}

} // namespace xp2::GameEffects::Effects
