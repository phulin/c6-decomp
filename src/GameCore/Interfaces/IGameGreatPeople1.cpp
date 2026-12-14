#include "GameCore/Interfaces/IGameGreatPeople1.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c88450
IGameGreatPeople1::IGameGreatPeople1() = default;

// Linux XP2 RVA 0x2c88470
::Types::GUID IGameGreatPeople1::GetInterfaceId() {
    return {0xdc0f46fc, 0x60fb, 0x4a85,
            {0xb3, 0x46, 0xb4, 0x81, 0x0c, 0xbd, 0x05, 0x28}};
}

} // namespace GameCore::Interfaces
