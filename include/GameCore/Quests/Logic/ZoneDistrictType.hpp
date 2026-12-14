#pragma once

#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"
#include "GameCore/Quests/Logic/BaseQuest.hpp"

namespace GameCore::Quests::Logic {

class ZoneDistrictType : public GameCore::Quests::Logic::BaseQuest {
public:
    // XP2 declaration 0x26ab2a0
    ZoneDistrictType();
    // XP2 declaration 0x2c99f50
    // XP2 declaration 0x2c99fb0
    virtual ~ZoneDistrictType();
    // XP2 declaration 0x2c99fd0
    virtual void WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c9a020
    virtual void ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c9a060
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;
    // XP2 declaration 0x2c9a150
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;
private:
    // XP2 declaration 0x2c9a380
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c9a520
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c9a540
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
public:
    // XP2 declaration 0x2c9a640
    virtual const char * GetTypeName() const;
private:
    GameCore::Message::Handle m_OnDistrictConstructed;  // 0x28
};

} // namespace GameCore::Quests::Logic
