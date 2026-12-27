#include "GameCore/Interfaces/IMapRiverManager1.hpp"
#include "GameCore/Map/Reflection/RiverFlood1.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IMapRiverManager1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8a810
::Types::GUID IMapRiverManager1::GetInterfaceId() {
    return {0x45e2721e, 0xc87e, 0x4421,
            {0x88, 0x1c, 0x88, 0xbf, 0x1b, 0x63, 0xc3, 0x38}};
}

} // namespace GameCore::Interfaces
