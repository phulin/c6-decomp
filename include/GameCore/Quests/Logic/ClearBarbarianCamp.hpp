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
    bool IsValidToStartQuest_Impl(PlayerTypes client, PlayerTypes actor) const override;
    void StartQuest_Impl(QuestData&, PlayerTypes client, PlayerTypes actor) override;
    void CompleteQuest_Impl(QuestData&) override;
    void CancelQuest_Impl(QuestData&) override;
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
