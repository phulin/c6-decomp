#pragma once

#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Quests/Logic/BaseQuest.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x26ab1a0
class SendTradeRoute : public GameCore::Quests::Logic::BaseQuest {
public:
    ~SendTradeRoute() override;
private:
    friend struct QuestLifetimeTest;
    // XP2 declaration 0x2c97a60
    virtual void StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor);
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
public:
    const char* GetTypeName() const override;
    // XP2 declaration 0x2c97af0
    void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) override;
    // XP2 declaration 0x2c97b00
    void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) override;
private:
    void SubscribeToSignals_Impl(Manager&) override;
    GameCore::Message::Handle m_OnTradeRouteStartedHandle;  // 0x28
};

} // namespace GameCore::Quests::Logic
