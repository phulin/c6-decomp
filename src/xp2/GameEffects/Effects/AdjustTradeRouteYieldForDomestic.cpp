#include "xp2/GameEffects/Effects/AdjustTradeRouteYieldForDomestic.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2354c00
const char * AdjustTradeRouteYieldForDomestic::GetTypeName() {
    /* XP2 assembly
    0x2354c00: lea    rax,[rip+0xabe439]        # 2e13040 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1590>
    0x2354c07: ret
    */
    xp2::unimplemented(0x2354c00);
}

// XP2 pending 0x2354c10
void AdjustTradeRouteYieldForDomestic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2354c10: ret
    */
    xp2::unimplemented(0x2354c10);
}

// XP2 pending 0x2432af0
AdjustTradeRouteYieldForDomestic::~AdjustTradeRouteYieldForDomestic() {
    /* XP2 assembly
    0x2432af0: push   rbx
    0x2432af1: mov    rbx,rdi
    0x2432af4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432af9: mov    rdi,rbx
    0x2432afc: pop    rbx
    0x2432afd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432af0);
}

// XP2 pending 0x24aeac0
AdjustTradeRouteYieldForDomestic::AdjustTradeRouteYieldForDomestic() {
    /* XP2 assembly
    0x24aeac0: push   rbx
    0x24aeac1: mov    rbx,rdi
    0x24aeac4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24aeac9: mov    rax,QWORD PTR [rip+0x1664b00]        # 3b135d0 <vtable for GameEffects::Effects::AdjustTradeRouteYieldForDomestic+0xd1cb8>
    0x24aead0: add    rax,0x10
    0x24aead4: mov    QWORD PTR [rbx],rax
    0x24aead7: add    rbx,0xc
    0x24aeadb: mov    rdi,rbx
    0x24aeade: pop    rbx
    0x24aeadf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x24aeac0);
}

} // namespace xp2::GameEffects::Effects
