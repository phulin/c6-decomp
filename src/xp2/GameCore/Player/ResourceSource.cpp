#include "xp2/GameCore/Player/ResourceSource.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b74a40
ResourceSource::ResourceSource() {
    /* XP2 assembly
    0x2b74a40: mov    DWORD PTR [rdi],0xffffffff
    0x2b74a46: mov    BYTE PTR [rdi+0xc],0x0
    0x2b74a4a: mov    QWORD PTR [rdi+0x4],0x0
    0x2b74a52: ret
    */
    xp2::unimplemented(0x2b74a40);
}

} // namespace xp2::GameCore::Player
