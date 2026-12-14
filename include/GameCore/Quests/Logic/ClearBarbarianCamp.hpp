#pragma once

#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"
#include "GameCore/Quests/Logic/BaseQuest.hpp"

namespace GameCore::Quests::Logic {

class ClearBarbarianCamp : public GameCore::Quests::Logic::BaseQuest {
public:
    // XP2 declaration 0x26ab1e0
    ClearBarbarianCamp();
    // XP2 declaration 0x2c95dd0
    // XP2 declaration 0x2c95e30
    virtual ~ClearBarbarianCamp();
private:
    // XP2 declaration 0x2c96020
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c960f0
    virtual void StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor);
    // XP2 declaration 0x2c96100
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c96120
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
public:
    // XP2 declaration 0x2c96350
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2c96360
    virtual void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c96370
    virtual void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);
private:
    GameCore::Message::Handle m_OnImprovementDestroyedByUnit;  // 0x28
};

} // namespace GameCore::Quests::Logic
