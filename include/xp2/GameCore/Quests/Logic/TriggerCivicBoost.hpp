#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Quests/Logic/BaseQuest.hpp"

namespace xp2::GameCore::Quests::Logic {

class TriggerCivicBoost : public GameCore::Quests::Logic::BaseQuest {
public:
    // XP2 declaration 0x2c98cc0
    // XP2 declaration 0x2c98d30
    virtual ~TriggerCivicBoost();
    // XP2 declaration 0x2c98d50
    virtual void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c98da0
    virtual void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c98de0
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;
    // XP2 declaration 0x2c98ed0
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;
private:
    // XP2 declaration 0x2c991e0
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c99380
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c993a0
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
public:
    // XP2 declaration 0x2c99440
    virtual const char * GetTypeName() const;
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCivicCulturevated;  // 0x28
    xp2::Type<"GameCore::Message::Handle"> m_OnCivicBoosted;  // 0x38
};

} // namespace xp2::GameCore::Quests::Logic
