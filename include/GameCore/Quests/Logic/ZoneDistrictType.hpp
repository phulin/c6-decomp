#pragma once

#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Quests/Logic/BaseQuest.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x26ab2a0
class ZoneDistrictType : public GameCore::Quests::Logic::BaseQuest {
public:
    ~ZoneDistrictType() override;
    // XP2 declaration 0x2c99fd0
    void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) override;
    // XP2 declaration 0x2c9a020
    void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) override;
    // XP2 declaration 0x2c9a060
    void GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const override;
    // XP2 declaration 0x2c9a150
    void GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const override;
private:
    friend struct QuestLifetimeTest;
    bool IsValidToStartQuest_Impl(PlayerTypes client, PlayerTypes actor) const override;
    void StartQuest_Impl(QuestData&, PlayerTypes client, PlayerTypes actor) override;
    void CompleteQuest_Impl(QuestData&) override;
    void CancelQuest_Impl(QuestData&) override;
public:
    const char* GetTypeName() const override;
private:
    void SubscribeToSignals_Impl(Manager&) override;
    GameCore::Message::Handle m_OnDistrictConstructed;  // 0x28
};

} // namespace GameCore::Quests::Logic
