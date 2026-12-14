#include "xp2/GameEffects/ITradeRouteInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x242fee0
ITradeRouteInterface::ITradeRouteInterface() {
    /* XP2 assembly
    0x242fee0: mov    rax,QWORD PTR [rip+0x16e0d81]        # 3b10c68 <vtable for GameEffects::ITradeRouteInterface+0xa0000>
    0x242fee7: add    rax,0x10
    0x242feeb: mov    QWORD PTR [rdi],rax
    0x242feee: ret
    */
    xp2::unimplemented(0x242fee0);
}

} // namespace xp2::GameEffects
