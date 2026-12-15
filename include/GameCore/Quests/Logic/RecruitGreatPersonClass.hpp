#pragma once

#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Quests/Logic/BaseQuest.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x26ab3a0
class RecruitGreatPersonClass : public GameCore::Quests::Logic::BaseQuest {
public:
    ~RecruitGreatPersonClass() override;
    // XP2 declaration 0x2c969c0
    void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) override;
    // XP2 declaration 0x2c96a10
    void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) override;
    // XP2 declaration 0x2c96a50
    void GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const override;
    // XP2 declaration 0x2c96b40
    void GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const override;
private:
    friend struct QuestLifetimeTest;
    // XP2 declaration 0x2c96dc0
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c96f70
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
public:
    const char* GetTypeName() const override;
private:
    void SubscribeToSignals_Impl(Manager&) override;
    GameCore::Message::Handle m_OnGreatPersonCreated;  // 0x28
};

} // namespace GameCore::Quests::Logic
