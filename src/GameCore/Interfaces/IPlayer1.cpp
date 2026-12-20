#include "GameCore/Interfaces/IPlayer1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8d150
IPlayer1::IPlayer1() = default;

// XP2 pending 0x2c8d170
::Types::GUID IPlayer1::GetInterfaceId() {
    /* XP2 assembly
    0x2c8d170: movabs rax,0x4998498a40e29452
    0x2c8d17a: movabs rdx,0xf8d9b7f56d5f3ebb
    0x2c8d184: ret
    */
    xp2::unimplemented(0x2c8d170);
}

} // namespace GameCore::Interfaces
