#include "GameCore/Interfaces/IGameNationalParks1.hpp"
#include "GameCore/GameNationalParks/Reflection/ParkData1.hpp"
#include "GameCore/NationalParkID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IGameNationalParks1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c88a60
::Types::GUID IGameNationalParks1::GetInterfaceId() {
    return {0xa8d6bda7, 0x1925, 0x483c,
            {0x83, 0x16, 0x32, 0x9d, 0xbd, 0x8b, 0x75, 0x97}};
}

} // namespace GameCore::Interfaces
