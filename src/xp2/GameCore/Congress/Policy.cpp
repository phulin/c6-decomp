#include "xp2/GameCore/Congress/Policy.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c4ff30
Policy::Policy(const GameCore::Congress::Policy &) {
    /* XP2 assembly
    0x2c4ff30: mov    rax,QWORD PTR [rip+0xebf059]        # 3b0ef90 <vtable for GameCore::Congress::Policy+0x27940>
    0x2c4ff37: add    rax,0x10
    0x2c4ff3b: mov    QWORD PTR [rdi],rax
    0x2c4ff3e: add    rdi,0x8
    0x2c4ff42: add    rsi,0x8
    0x2c4ff46: mov    edx,0x10c
    0x2c4ff4b: jmp    1e25e30 <memcpy@plt>
    */
    xp2::unimplemented(0x2c4ff30);
}

// XP2 pending 0x2c50a50
Policy::Policy(GameCore::Congress::Policy &&) {
    /* XP2 assembly
    0x2c50a50: mov    rax,QWORD PTR [rip+0xebe539]        # 3b0ef90 <vtable for GameCore::Congress::Policy+0x27940>
    0x2c50a57: add    rax,0x10
    0x2c50a5b: mov    QWORD PTR [rdi],rax
    0x2c50a5e: add    rdi,0x8
    0x2c50a62: add    rsi,0x8
    0x2c50a66: mov    edx,0x10c
    0x2c50a6b: jmp    1e25e30 <memcpy@plt>
    */
    xp2::unimplemented(0x2c50a50);
}

} // namespace xp2::GameCore::Congress
