#include "xp2/GameEffects/Effects/AdjustTradeRouteYieldForInternational.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2354db0
const char * AdjustTradeRouteYieldForInternational::GetTypeName() {
    /* XP2 assembly
    0x2354db0: lea    rax,[rip+0xabe2b6]        # 2e1306d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x15bd>
    0x2354db7: ret
    */
    xp2::unimplemented(0x2354db0);
}

// XP2 pending 0x2354dc0
void AdjustTradeRouteYieldForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2354dc0: ret
    */
    xp2::unimplemented(0x2354dc0);
}

// XP2 pending 0x2432b10
AdjustTradeRouteYieldForInternational::~AdjustTradeRouteYieldForInternational() {
    /* XP2 assembly
    0x2432b10: push   rbx
    0x2432b11: mov    rbx,rdi
    0x2432b14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432b19: mov    rdi,rbx
    0x2432b1c: pop    rbx
    0x2432b1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432b10);
}

// XP2 pending 0x24af070
AdjustTradeRouteYieldForInternational::AdjustTradeRouteYieldForInternational() {
    /* XP2 assembly
    0x24af070: push   rbx
    0x24af071: mov    rbx,rdi
    0x24af074: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24af079: mov    rax,QWORD PTR [rip+0x166f4f8]        # 3b1e578 <vtable for GameEffects::Effects::AdjustTradeRouteYieldForInternational+0xdcbc0>
    0x24af080: add    rax,0x10
    0x24af084: mov    QWORD PTR [rbx],rax
    0x24af087: add    rbx,0xc
    0x24af08b: mov    rdi,rbx
    0x24af08e: pop    rbx
    0x24af08f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x24af070);
}

} // namespace xp2::GameEffects::Effects
