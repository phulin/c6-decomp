#include "GameCore/Interfaces/IMapUnits1.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IMapUnits1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8c270
::Types::GUID IMapUnits1::GetInterfaceId() {
    return {0xee392216, 0xe150, 0x4ba4,
            {0xbc, 0x71, 0xf5, 0xba, 0x7f, 0x68, 0x0d, 0xe4}};
}

} // namespace GameCore::Interfaces
