#include "xp2/GameEffects/Effects/AdjustTradeRouteCapacity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23547d0
const char * AdjustTradeRouteCapacity::GetTypeName() {
    /* XP2 assembly
    0x23547d0: lea    rax,[rip+0xabe7cf]        # 2e12fa6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x14f6>
    0x23547d7: ret
    */
    xp2::unimplemented(0x23547d0);
}

// XP2 pending 0x23547e0
void AdjustTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23547e0: ret
    */
    xp2::unimplemented(0x23547e0);
}

// XP2 pending 0x2432a70
AdjustTradeRouteCapacity::~AdjustTradeRouteCapacity() {
    /* XP2 assembly
    0x2432a70: push   rbx
    0x2432a71: mov    rbx,rdi
    0x2432a74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432a79: mov    rdi,rbx
    0x2432a7c: pop    rbx
    0x2432a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432a70);
}

// XP2 pending 0x24ad4c0
AdjustTradeRouteCapacity::AdjustTradeRouteCapacity() {
    /* XP2 assembly
    0x24ad4c0: push   rbx
    0x24ad4c1: mov    rbx,rdi
    0x24ad4c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24ad4c9: mov    rax,QWORD PTR [rip+0x1668900]        # 3b15dd0 <vtable for GameEffects::Effects::AdjustTradeRouteCapacity+0xd4738>
    0x24ad4d0: add    rax,0x10
    0x24ad4d4: mov    QWORD PTR [rbx],rax
    0x24ad4d7: pop    rbx
    0x24ad4d8: ret
    */
    xp2::unimplemented(0x24ad4c0);
}

} // namespace xp2::GameEffects::Effects
