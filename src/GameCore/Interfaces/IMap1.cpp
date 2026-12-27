#include "GameCore/Interfaces/IMap1.hpp"
#include "GameCore/Interfaces/IMapCities1.hpp"
#include "GameCore/Interfaces/IMapUnits1.hpp"
#include "GameCore/Interfaces/IPlot1.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/Reflection/Constants1.hpp"
#include "GameCore/Map/Reflection/Counts1.hpp"
#include "GameCore/Map/Reflection/Resources1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IMap1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8a7a0
::Types::GUID IMap1::GetInterfaceId() {
    return {0x0391da0d, 0x0158, 0x492b,
            {0xbf, 0x5d, 0xe9, 0x32, 0x82, 0x7f, 0x40, 0x37}};
}

} // namespace GameCore::Interfaces
