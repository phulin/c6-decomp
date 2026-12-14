#include "GameCore/Interfaces/IGameClimateManager1.hpp"

namespace GameCore::Interfaces {

// XP2 pending 0x2c86b60
::Types::GUID IGameClimateManager1::GetInterfaceId() {
    /* XP2 assembly
    0x2c86b60: movabs rax,0x40b5513739c4854f
    0x2c86b6a: movabs rdx,0x89fed7f7d91ba8ac
    0x2c86b74: ret
    */
    xp2::unimplemented(0x2c86b60);
}

// Linux XP2 RVA 0x2c87af0
IGameClimateManager1::IGameClimateManager1() = default;

} // namespace GameCore::Interfaces
