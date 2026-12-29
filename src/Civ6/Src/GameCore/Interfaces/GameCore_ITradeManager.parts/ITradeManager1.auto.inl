#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_ITradeManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_TradeManager_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_TradeManager_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
namespace GameCore::Interfaces {
inline ::Types::GUID ITradeManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0x2fc63efd, 0xa7ea, 0x41c5,
            {0xa6, 0xd8, 0xeb, 0xfa, 0x33, 0x3e, 0x65, 0xde}};
    return id;
}
}
