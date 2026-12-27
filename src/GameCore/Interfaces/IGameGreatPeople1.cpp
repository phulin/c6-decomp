#include "GameCore/Interfaces/IGameGreatPeople1.hpp"
#include "GameCore/GameGreatPeople/Reflection/TimelineEntry1.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/Interfaces/IGameGreatPeople1.cpp.h"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c88470
::Types::GUID IGameGreatPeople1::GetInterfaceId() {
    return {0xdc0f46fc, 0x60fb, 0x4a85,
            {0xb3, 0x46, 0xb4, 0x81, 0x0c, 0xbd, 0x05, 0x28}};
}

} // namespace GameCore::Interfaces
