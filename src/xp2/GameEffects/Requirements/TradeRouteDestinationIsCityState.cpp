#include "xp2/GameEffects/Requirements/TradeRouteDestinationIsCityState.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c9bf0
void TradeRouteDestinationIsCityState::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c9bf0: ret
    */
    xp2::unimplemented(0x23c9bf0);
}

// XP2 pending 0x2437230
TradeRouteDestinationIsCityState::~TradeRouteDestinationIsCityState() {
    /* XP2 assembly
    0x2437230: push   rbx
    0x2437231: mov    rbx,rdi
    0x2437234: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437239: mov    rdi,rbx
    0x243723c: pop    rbx
    0x243723d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437230);
}

// XP2 pending 0x25dda50
TradeRouteDestinationIsCityState::TradeRouteDestinationIsCityState() {
    /* XP2 assembly
    0x25dda50: push   rbx
    0x25dda51: mov    rbx,rdi
    0x25dda54: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25dda59: mov    rax,QWORD PTR [rip+0x1535268]        # 3b12cc8 <vtable for GameEffects::Requirements::TradeRouteDestinationIsCityState+0xbb420>
    0x25dda60: add    rax,0x10
    0x25dda64: mov    QWORD PTR [rbx],rax
    0x25dda67: pop    rbx
    0x25dda68: ret
    */
    xp2::unimplemented(0x25dda50);
}

} // namespace xp2::GameEffects::Requirements
