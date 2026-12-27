#pragma once
#include "GameCore/Interfaces/ICalendar1.hpp"
#include "Localization/String.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID ICalendar1::GetInterfaceId() {
    static const ::Types::GUID id = {0x26f489c6, 0x9547, 0x401c,
            {0xb4, 0xc1, 0x3f, 0x1a, 0x2f, 0xa9, 0xa1, 0x26}};
    return id;
}
}
