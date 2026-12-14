#include "xp2/GameCore/City/IInitializationParameters.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x263e210
IInitializationParameters::IInitializationParameters() {
    /* XP2 assembly
    0x263e210: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x263e217: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x263e21e: ret
    */
    xp2::unimplemented(0x263e210);
}

} // namespace xp2::GameCore::City
