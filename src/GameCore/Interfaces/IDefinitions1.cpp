#include "GameCore/Interfaces/IDefinitions1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c80c10
IDefinitions1::IDefinitions1() = default;

// XP2 pending 0x2c80c50
::Types::GUID IDefinitions1::GetInterfaceId() {
    /* XP2 assembly
    0x2c80c50: movabs rax,0x413726889157dce6
    0x2c80c5a: movabs rdx,0xddffacf524c58488
    0x2c80c64: ret
    */
    xp2::unimplemented(0x2c80c50);
}

} // namespace GameCore::Interfaces
