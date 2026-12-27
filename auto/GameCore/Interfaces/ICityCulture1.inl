#pragma once
#include "GameCore/Interfaces/ICityCulture1.hpp"
#include "GameCore/CityCulture/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID ICityCulture1::GetInterfaceId() {
    static const ::Types::GUID id = {0x2a86b29f, 0x3cee, 0x4ffb,
            {0x99, 0xbe, 0x59, 0x14, 0x39, 0x8b, 0x8d, 0xf8}};
    return id;
}
}
