#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::QuestsManager::Reflection { struct Constants1; }
namespace GameCore::QuestsManager::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class IQuestsManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c92b10
    static ::Types::GUID GetInterfaceId();
    virtual bool HasActiveQuestFromPlayer(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) = 0;
    virtual void FillCache(GameCore::QuestsManager::Reflection::Constants1 *) = 0;
    virtual void FillCache(GameCore::QuestsManager::Reflection::Variants1 *, bool) = 0;
};

} // namespace GameCore::Interfaces

#include "Civ6/Src/GameCore/Interfaces/GameCore_QuestsManager_Reflection.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IQuestsManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0xaa3d4999, 0x730c, 0x492a,
            {0x99, 0x20, 0xc7, 0x4f, 0x37, 0xb8, 0x9d, 0x90}};
    return id;
}
}
