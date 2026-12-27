#pragma once
#include "GameCore/Interfaces/IQuestsManager1.hpp"
#include "GameCore/QuestsManager/Reflection/Constants1.hpp"
#include "GameCore/QuestsManager/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IQuestsManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0xaa3d4999, 0x730c, 0x492a,
            {0x99, 0x20, 0xc7, 0x4f, 0x37, 0xb8, 0x9d, 0x90}};
    return id;
}
}
