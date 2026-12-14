#pragma once

#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"

namespace GameCore::Quests::Logic {

class BaseQuest {
public:
    // XP2 declaration 0x2c94c80
    // XP2 declaration 0x2c94cf0
    virtual ~BaseQuest();
    // XP2 declaration 0x2c94d50
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;
    // XP2 declaration 0x2c94df0
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;
    // XP2 declaration 0x2c94e90
    virtual void GetReward(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;
private:
    GameCore::Message::Handle m_OnWarDeclaredHandle;  // 0x8
    GameCore::Message::Handle m_OnPlayerDestroyedHandle;  // 0x18
};

} // namespace GameCore::Quests::Logic
