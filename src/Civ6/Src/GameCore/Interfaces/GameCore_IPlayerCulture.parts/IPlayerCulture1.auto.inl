#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerCulture.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerCulture1::GetInterfaceId() {
    static const ::Types::GUID id = {0x3ace51f4, 0x13a5, 0x405e,
            {0xb5, 0xa1, 0x6f, 0xe6, 0x94, 0xf0, 0x62, 0xc3}};
    return id;
}
}
