#include "xp2/GameCore/ImprovementInitializationParameters.hpp"

namespace xp2::GameCore {

// XP2 pending 0x28bcf70
ImprovementInitializationParameters::ImprovementInitializationParameters() {
    /* XP2 assembly
    0x28bcf70: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x28bcf77: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x28bcf7e: mov    BYTE PTR [rdi+0xc],0x0
    0x28bcf82: ret
    */
    xp2::unimplemented(0x28bcf70);
}

} // namespace xp2::GameCore
