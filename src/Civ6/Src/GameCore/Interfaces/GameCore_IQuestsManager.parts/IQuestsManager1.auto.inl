#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_IQuestsManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_QuestsManager_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_QuestsManager_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IQuestsManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0xaa3d4999, 0x730c, 0x492a,
            {0x99, 0x20, 0xc7, 0x4f, 0x37, 0xb8, 0x9d, 0x90}};
    return id;
}
}
