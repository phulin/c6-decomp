#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Quests/Logic/BaseQuest.hpp"

namespace xp2::GameCore::Quests::Logic {

class TrainUnitType : public GameCore::Quests::Logic::BaseQuest {
public:
    // XP2 declaration 0x2c97c30
    // XP2 declaration 0x2c97cd0
    virtual ~TrainUnitType();
    // XP2 declaration 0x2c97cf0
    virtual void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c97d40
    virtual void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c97d80
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;
    // XP2 declaration 0x2c97e70
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;
private:
    // XP2 declaration 0x2c982e0
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c98480
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c984a0
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
public:
    // XP2 declaration 0x2c986e0
    virtual const char * GetTypeName() const;
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitCreated;  // 0x28
    xp2::Type<"GameCore::Message::Handle"> m_OnTechnologyResearched;  // 0x38
    xp2::Type<"GameCore::Message::Handle"> m_OnCivicCulturevated;  // 0x48
};

} // namespace xp2::GameCore::Quests::Logic
