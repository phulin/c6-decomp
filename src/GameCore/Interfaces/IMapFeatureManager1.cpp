#include "GameCore/Interfaces/IMapFeatureManager1.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IMapFeatureManager1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8a850
::Types::GUID IMapFeatureManager1::GetInterfaceId() {
    return {0x9ac1e6dd, 0x06bd, 0x4a3b,
            {0xb8, 0x8c, 0x20, 0xe1, 0x31, 0x66, 0x31, 0x73}};
}

} // namespace GameCore::Interfaces
