#include "GameCore/Interfaces/IDefinitions2.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c80c30
IDefinitions2::IDefinitions2() = default;

// XP2 pending 0x2c80c70
::Types::GUID IDefinitions2::GetInterfaceId() {
    /* XP2 assembly
    0x2c80c70: movabs rax,0x4b0d4f8653a1c1f0
    0x2c80c7a: movabs rdx,0x22f30abaff9dd6a6
    0x2c80c84: ret
    */
    xp2::unimplemented(0x2c80c70);
}

} // namespace GameCore::Interfaces
