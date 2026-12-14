#pragma once

#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"
#include "GameCore/Quests/Logic/BaseQuest.hpp"

namespace GameCore::Quests::Logic {

class RecruitGreatPersonClass : public GameCore::Quests::Logic::BaseQuest {
public:
    // XP2 declaration 0x26ab3a0
    RecruitGreatPersonClass();
    // XP2 declaration 0x2c96940
    // XP2 declaration 0x2c969a0
    virtual ~RecruitGreatPersonClass();
    // XP2 declaration 0x2c969c0
    virtual void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c96a10
    virtual void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c96a50
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;
    // XP2 declaration 0x2c96b40
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;
private:
    // XP2 declaration 0x2c96dc0
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c96f70
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c96f90
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
public:
    // XP2 declaration 0x2c97060
    virtual const char * GetTypeName() const;
private:
    GameCore::Message::Handle m_OnGreatPersonCreated;  // 0x28
};

} // namespace GameCore::Quests::Logic
