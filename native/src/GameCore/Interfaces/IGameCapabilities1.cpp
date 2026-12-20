#include "GameCore/Interfaces/IGameCapabilities1.hpp"
#include "Types/guid_t.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x293b310
::Types::GUID IGameCapabilities1::GetInterfaceId() {
    return {0xcfd08693, 0xfa4a, 0x4d15,
            {0xb7, 0x9f, 0x45, 0x5a, 0xd5, 0x18, 0x8c, 0xe4}};
}

} // namespace GameCore::Interfaces
