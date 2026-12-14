#include "xp2/GameCore/Message/ISignal.hpp"

namespace xp2::GameCore::Message {

// XP2 pending 0x243ef30
ISignal::ISignal() {
    /* XP2 assembly
    0x243ef30: mov    rax,QWORD PTR [rip+0x16cbf11]        # 3b0ae48 <vtable for GameCore::Message::ISignal+0x9a040>
    0x243ef37: add    rax,0x10
    0x243ef3b: mov    QWORD PTR [rdi],rax
    0x243ef3e: ret
    */
    xp2::unimplemented(0x243ef30);
}

} // namespace xp2::GameCore::Message
