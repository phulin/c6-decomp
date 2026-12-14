#include "xp2/GameCore/Interfaces/functions.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x290bbc0
xp2::Types::GUID IEngineUtility1::GetInterfaceId() {
    /* XP2 assembly
    0x290bbc0: movabs rax,0x41d578a827ce99c2
    0x290bbca: movabs rdx,0xaf473e087c56a291
    0x290bbd4: ret
    */
    xp2::unimplemented(0x290bbc0);
}

} // namespace xp2::GameCore::Interfaces
