#include "GameCore/Interfaces/IPlayerCities1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c8d710
IPlayerCities1::IPlayerCities1() = default;

// Linux XP2 RVA 0x2c8d730
::Types::GUID IPlayerCities1::GetInterfaceId() {
    return {0xeb356ec3, 0xeac0, 0x4a29,
            {0x83, 0xf5, 0xcf, 0xad, 0x0f, 0x4f, 0xfa, 0xf0}};
}

} // namespace GameCore::Interfaces
