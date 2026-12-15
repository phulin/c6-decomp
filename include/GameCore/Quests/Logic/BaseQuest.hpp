#pragma once

#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Quests::Logic {

class BaseQuest {
public:
    BaseQuest();
    virtual ~BaseQuest();
    virtual const char* GetTypeName() const = 0;
    QuestTypes GetType() const;
    void SubscribeToSignals(Manager&);
    bool IsValidToStartQuest(PlayerTypes client, PlayerTypes actor) const;
    void StartQuest(QuestData&, PlayerTypes client, PlayerTypes actor, int id);
    bool CompleteQuest(QuestData&);
    void CancelQuest(QuestData&);
    // XP2 declaration 0x2c94d50
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;
    // XP2 declaration 0x2c94df0
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;
    // XP2 declaration 0x2c94e90
    virtual void GetReward(const GameCore::Quests::QuestData & kQuestData, String::Basic & sText) const;
    virtual void WriteParameterData(Serialization::OStream&, const QuestData&) = 0;
    virtual void ReadParameterData(Serialization::IStream&, QuestData&) = 0;
protected:
    Manager& GetManager() const;
    void GiveFreeToken(Player::Instance& actor, PlayerTypes client);
private:
    friend struct QuestLifetimeTest;
    friend struct QuestCallbackTest;
    virtual void SubscribeToSignals_Impl(Manager&) = 0;
    virtual bool IsValidToStartQuest_Impl(PlayerTypes, PlayerTypes) const = 0;
    virtual void StartQuest_Impl(QuestData&, PlayerTypes, PlayerTypes) = 0;
    virtual void CompleteQuest_Impl(QuestData&) = 0;
    virtual void CancelQuest_Impl(QuestData&) = 0;
    GameCore::Message::Handle m_OnWarDeclaredHandle;  // 0x8
    GameCore::Message::Handle m_OnPlayerDestroyedHandle;  // 0x18
};

} // namespace GameCore::Quests::Logic
