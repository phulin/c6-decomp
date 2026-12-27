#include "GameCore/Interfaces/IMapCityPlots1.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IMapCityPlots1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8a830
::Types::GUID IMapCityPlots1::GetInterfaceId() {
    return {0x075ccd12, 0xaa65, 0x4496,
            {0xa6, 0x5d, 0xca, 0x7f, 0x12, 0xcf, 0x64, 0xfd}};
}

} // namespace GameCore::Interfaces
