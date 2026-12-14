#pragma once

#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"
#include "GameCore/Quests/Logic/BaseQuest.hpp"

namespace GameCore::Quests::Logic {

class ConvertCapitalToReligion : public GameCore::Quests::Logic::BaseQuest {
public:
    // XP2 declaration 0x26ab160
    ConvertCapitalToReligion();
    // XP2 declaration 0x2c964a0
    // XP2 declaration 0x2c96500
    virtual ~ConvertCapitalToReligion();
    // XP2 declaration 0x2c96520
    virtual void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c96560
    virtual void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);
private:
    // XP2 declaration 0x2c967a0
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c967c0
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
public:
    // XP2 declaration 0x2c96810
    virtual const char * GetTypeName() const;
private:
    GameCore::Message::Handle m_OnCityChangesReligionHandle;  // 0x28
};

} // namespace GameCore::Quests::Logic
