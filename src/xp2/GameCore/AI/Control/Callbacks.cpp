#include "xp2/GameCore/AI/Control/Callbacks.hpp"

namespace xp2::GameCore::AI::Control {

// XP2 pending 0x213c5d0
Callbacks::Callbacks() {
    /* XP2 assembly
    0x213c5d0: mov    rax,QWORD PTR [rip+0x19e1fe9]        # 3b1e5c0 <vtable for GameCore::AI::Control::Callbacks+0x101448>
    0x213c5d7: add    rax,0x10
    0x213c5db: mov    QWORD PTR [rdi],rax
    0x213c5de: ret
    */
    xp2::unimplemented(0x213c5d0);
}

// XP2 pending 0x213d490
const String::Basic & Callbacks::GetName() const {
    /* XP2 assembly
    0x213d490: mov    rax,QWORD PTR [rip+0x19dabc9]        # 3b18060 <GameCore::AI::Control::Callbacks::s_DefaultName-0xe88d8>
    0x213d497: ret
    */
    xp2::unimplemented(0x213d490);
}

} // namespace xp2::GameCore::AI::Control
