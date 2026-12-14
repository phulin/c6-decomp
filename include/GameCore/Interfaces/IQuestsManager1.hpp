#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::QuestsManager::Reflection {
struct Constants1;
struct Variants1;
}

namespace GameCore::Interfaces {

class IQuestsManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    IQuestsManager1();
    static ::Types::GUID GetInterfaceId();

    virtual bool HasActiveQuestFromPlayer(GameCore::PlayerTypes eActor, GameCore::PlayerTypes eFromPlayer, GameCore::QuestTypes eQuest) = 0;
    virtual void FillCache(GameCore::QuestsManager::Reflection::Constants1 * pkData) = 0;
    virtual void FillCache(GameCore::QuestsManager::Reflection::Variants1 * pkData, bool bOnlyChanged) = 0;
};

} // namespace GameCore::Interfaces
