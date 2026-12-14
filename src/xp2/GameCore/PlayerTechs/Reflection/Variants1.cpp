#include "xp2/GameCore/PlayerTechs/Reflection/Variants1.hpp"

namespace xp2::GameCore::PlayerTechs::Reflection {

// XP2 pending 0x27ecd80
Variants1::Variants1() {
    /* XP2 assembly
    0x27ecd80: mov    eax,0xffffffff
    0x27ecd85: mov    QWORD PTR [rdi],rax
    0x27ecd88: ret
    */
    xp2::unimplemented(0x27ecd80);
}

} // namespace xp2::GameCore::PlayerTechs::Reflection
