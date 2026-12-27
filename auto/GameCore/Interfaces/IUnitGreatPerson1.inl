#pragma once
#include "GameCore/Interfaces/IUnitGreatPerson1.hpp"
#include "GameCore/UnitGreatPerson/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IUnitGreatPerson1::GetInterfaceId() {
    static const ::Types::GUID id = {0x301d4f08, 0x49ff, 0x4e1c,
            {0x9b, 0x56, 0xfd, 0xf5, 0xba, 0x88, 0x66, 0xcf}};
    return id;
}
}
