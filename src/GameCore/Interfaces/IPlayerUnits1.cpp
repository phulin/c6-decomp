#include "GameCore/Interfaces/IPlayerUnits1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c91430
IPlayerUnits1::IPlayerUnits1() = default;

// Linux XP2 RVA 0x2c91450
::Types::GUID IPlayerUnits1::GetInterfaceId() {
    return {0xac276894, 0xeece, 0x407e,
            {0x9f, 0x05, 0x7b, 0xb6, 0x16, 0x49, 0x0b, 0x7b}};
}

} // namespace GameCore::Interfaces
