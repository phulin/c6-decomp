#include "GameCore/Interfaces/IMapRiverManager1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8a810
::Types::GUID IMapRiverManager1::GetInterfaceId() {
    return {0x45e2721e, 0xc87e, 0x4421,
            {0x88, 0x1c, 0x88, 0xbf, 0x1b, 0x63, 0xc3, 0x38}};
}

// Linux XP2 RVA 0x2c8bc90
IMapRiverManager1::IMapRiverManager1() = default;

} // namespace GameCore::Interfaces
