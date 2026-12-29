#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerTrade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTrade_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerTrade1::GetInterfaceId() {
    static const ::Types::GUID id = {0x38523815, 0x4607, 0x4cc7,
            {0xb1, 0x28, 0xb8, 0xe7, 0xd6, 0xd3, 0x78, 0x48}};
    return id;
}
}
