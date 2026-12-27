#include "GameCore/Interfaces/ICityCitizens1.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/ICityCitizens1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c7b200
::Types::GUID ICityCitizens1::GetInterfaceId() {
    return {0xacb292c2, 0xddd9, 0x4262,
            {0x99, 0xf4, 0xd3, 0x20, 0xde, 0x86, 0x33, 0x75}};
}

} // namespace GameCore::Interfaces
