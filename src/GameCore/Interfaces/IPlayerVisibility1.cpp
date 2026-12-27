#include "GameCore/Interfaces/IPlayerVisibility1.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IPlayerVisibility1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c91820
::Types::GUID IPlayerVisibility1::GetInterfaceId() {
    return {0x846d67d1, 0x63bd, 0x4607,
            {0xb9, 0xf6, 0x37, 0xcf, 0xc3, 0xe9, 0x3c, 0xbf}};
}

} // namespace GameCore::Interfaces
