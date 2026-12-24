#include "GameCore/Interfaces/ICalendar1.hpp"
#include "Localization/String.hpp"
#include "Types/guid_t.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c79240
::Types::GUID ICalendar1::GetInterfaceId() {
    return {0x26f489c6, 0x9547, 0x401c,
            {0xb4, 0xc1, 0x3f, 0x1a, 0x2f, 0xa9, 0xa1, 0x26}};
}

} // namespace GameCore::Interfaces
