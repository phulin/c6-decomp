#pragma once

#include "Libraries.hpp"

namespace GameCore::QuestsManager::Reflection { struct Constants1; }
namespace GameCore::QuestsManager::Reflection { struct Variants1; }

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/QuestTypes.hpp"
#include "Types/GUID.hpp"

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
