#pragma once

#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Quests/Logic/BaseQuest.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x26ab1e0
class ClearBarbarianCamp : public GameCore::Quests::Logic::BaseQuest {
public:
    ~ClearBarbarianCamp() override;
private:
    friend struct QuestLifetimeTest;
    // XP2 declaration 0x2c96020
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c960f0
    virtual void StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor);
    // XP2 declaration 0x2c96100
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
public:
    const char* GetTypeName() const override;
    // XP2 declaration 0x2c96360
    void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) override;
    // XP2 declaration 0x2c96370
    void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) override;
private:
    void SubscribeToSignals_Impl(Manager&) override;
    GameCore::Message::Handle m_OnImprovementDestroyedByUnit;  // 0x28
};

} // namespace GameCore::Quests::Logic
