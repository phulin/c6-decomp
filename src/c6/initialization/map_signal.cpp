#include "c6/initialization/map_signal.hpp"

namespace c6::initialization {

// XP2 pending 0x200d9c0
size_t MessageHandle::get() const {
    /* XP2 assembly
    0x200d9c0: mov    rax,QWORD PTR [rdi]
    0x200d9c3: ret
    */
    ::xp2::unimplemented(0x200d9c0);
}

} // namespace c6::initialization
