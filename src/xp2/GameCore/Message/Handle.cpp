#include "xp2/GameCore/Message/Handle.hpp"

namespace xp2::GameCore::Message {

// XP2 pending 0x200d9c0
size_t Handle::get() const {
    /* XP2 assembly
    0x200d9c0: mov    rax,QWORD PTR [rdi]
    0x200d9c3: ret
    */
    xp2::unimplemented(0x200d9c0);
}

} // namespace xp2::GameCore::Message
