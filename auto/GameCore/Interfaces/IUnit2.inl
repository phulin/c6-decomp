#pragma once
#include "GameCore/Interfaces/IUnit2.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline IUnit2::~IUnit2() = default;
}
namespace GameCore::Interfaces {
inline ::Types::GUID IUnit2::GetInterfaceId() {
    static const ::Types::GUID id = {0xa6101af7, 0x7d08, 0x406b,
            {0xbf, 0x30, 0x81, 0xc9, 0xbc, 0x73, 0x3b, 0x38}};
    return id;
}
}
