#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Quests/Logic/BaseQuest.hpp"

namespace xp2::GameCore::Quests::Logic {

class TriggerTechBoost : public GameCore::Quests::Logic::BaseQuest {
public:
    // XP2 declaration 0x2c995f0
    // XP2 declaration 0x2c99660
    virtual ~TriggerTechBoost();
    // XP2 declaration 0x2c99680
    virtual void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c996d0
    virtual void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c99710
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;
    // XP2 declaration 0x2c99800
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;
private:
    // XP2 declaration 0x2c99b40
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c99ce0
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c99d00
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
public:
    // XP2 declaration 0x2c99da0
    virtual const char * GetTypeName() const;
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnTechnologyResearched;  // 0x28
    xp2::Type<"GameCore::Message::Handle"> m_OnTechnologyBoosted;  // 0x38
};

} // namespace xp2::GameCore::Quests::Logic
