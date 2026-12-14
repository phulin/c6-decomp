#pragma once

#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"
#include "GameCore/Quests/Logic/BaseQuest.hpp"

namespace GameCore::Quests::Logic {

class SendTradeRoute : public GameCore::Quests::Logic::BaseQuest {
public:
    // XP2 declaration 0x26ab1a0
    SendTradeRoute();
    // XP2 declaration 0x2c97820
    // XP2 declaration 0x2c97880
    virtual ~SendTradeRoute();
private:
    // XP2 declaration 0x2c97a60
    virtual void StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor);
    // XP2 declaration 0x2c97a90
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
public:
    // XP2 declaration 0x2c97ae0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2c97af0
    virtual void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c97b00
    virtual void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);
private:
    GameCore::Message::Handle m_OnTradeRouteStartedHandle;  // 0x28
};

} // namespace GameCore::Quests::Logic
