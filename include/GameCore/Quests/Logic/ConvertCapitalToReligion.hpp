#pragma once

#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Quests/Logic/BaseQuest.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x26ab160
class ConvertCapitalToReligion : public GameCore::Quests::Logic::BaseQuest {
public:
    ~ConvertCapitalToReligion() override;
    // XP2 declaration 0x2c96520
    void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) override;
    // XP2 declaration 0x2c96560
    void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) override;
private:
    friend struct QuestLifetimeTest;
    // XP2 declaration 0x2c967a0
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
public:
    const char* GetTypeName() const override;
private:
    void SubscribeToSignals_Impl(Manager&) override;
    GameCore::Message::Handle m_OnCityChangesReligionHandle;  // 0x28
};

} // namespace GameCore::Quests::Logic
