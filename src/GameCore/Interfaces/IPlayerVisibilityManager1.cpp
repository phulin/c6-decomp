#include "GameCore/Interfaces/IPlayerVisibilityManager1.hpp"
#include "GameCore/Interfaces/IPlayerVisibility1.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IPlayerVisibilityManager1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c91e50
::Types::GUID IPlayerVisibilityManager1::GetInterfaceId() {
    return {0x1585d10b, 0x80ea, 0x4c4c,
            {0x91, 0x46, 0x21, 0xef, 0xc0, 0x9d, 0x03, 0xcf}};
}

} // namespace GameCore::Interfaces
