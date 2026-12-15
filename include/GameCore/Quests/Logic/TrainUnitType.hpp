#pragma once

#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Quests/Logic/BaseQuest.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x26ab220
class TrainUnitType : public GameCore::Quests::Logic::BaseQuest {
public:
    ~TrainUnitType() override;
    // XP2 declaration 0x2c97cf0
    void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) override;
    // XP2 declaration 0x2c97d40
    void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) override;
    // XP2 declaration 0x2c97d80
    void GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const override;
    // XP2 declaration 0x2c97e70
    void GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const override;
private:
    friend struct QuestLifetimeTest;
    // XP2 declaration 0x2c982e0
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c98480
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
public:
    const char* GetTypeName() const override;
private:
    void SubscribeToSignals_Impl(Manager&) override;
    GameCore::Message::Handle m_OnUnitCreated;  // 0x28
    GameCore::Message::Handle m_OnTechnologyResearched;  // 0x38
    GameCore::Message::Handle m_OnCivicCulturevated;  // 0x48
};

} // namespace GameCore::Quests::Logic
