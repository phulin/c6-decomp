#pragma once
#include "GameCore/Interfaces/IGameGreatPeople1.hpp"
#include "GameCore/GameGreatPeople/Reflection/TimelineEntry1.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IGameGreatPeople1::GetInterfaceId() {
    static const ::Types::GUID id = {0xdc0f46fc, 0x60fb, 0x4a85,
            {0xb3, 0x46, 0xb4, 0x81, 0x0c, 0xbd, 0x05, 0x28}};
    return id;
}
}
