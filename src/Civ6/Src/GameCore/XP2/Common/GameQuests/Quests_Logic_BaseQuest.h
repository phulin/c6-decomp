#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameCore::Quests { class QuestData; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Quests::Logic {

class BaseQuest {
    GameCore::Message::Handle m_OnWarDeclaredHandle;
    GameCore::Message::Handle m_OnPlayerDestroyedHandle;
public:
    // XP2 declaration 0x2c94c30
    BaseQuest();
    // XP2 declaration 0x2c94c80
    // XP2 declaration 0x2c94cf0
    virtual ~BaseQuest();
    virtual const char * GetTypeName() const = 0;
    // XP2 declaration 0x2c94d00
    GameCore::QuestTypes GetType() const;
    // XP2 declaration 0x2c94d50
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, ::String::Basic & sText) const;
    // XP2 declaration 0x2c94df0
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, ::String::Basic & sText) const;
    // XP2 declaration 0x2c94e90
    virtual void GetReward(const GameCore::Quests::QuestData & kQuestData, ::String::Basic & sText) const;
    // XP2 declaration 0x2c94f80
    void SubscribeToSignals();
    // XP2 declaration 0x2c95230
    bool IsValidToStartQuest(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c95310
    void StartQuest(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor, int iID);
    // XP2 declaration 0x2c95530
    bool CompleteQuest(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c95710
    void CancelQuest(GameCore::Quests::QuestData & kQuestData);
    virtual void WriteParameterData(::Serialization::OStream &, const GameCore::Quests::QuestData &) = 0;
    virtual void ReadParameterData(::Serialization::IStream &, GameCore::Quests::QuestData &) = 0;
private:
    virtual void SubscribeToSignals_Impl() = 0;
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes, GameCore::PlayerTypes) const = 0;
    virtual void StartQuest_Impl(GameCore::Quests::QuestData &, GameCore::PlayerTypes, GameCore::PlayerTypes) = 0;
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData &) = 0;
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData &) = 0;
    // XP2 declaration 0x2c950f0
    void OnWarDeclared(const GameCore::Player::Instance * pAttacker, const GameCore::Player::Instance * pDefender, GameCore::WarTypes eWarType, bool bIsJointWar);
    // XP2 declaration 0x2c951a0
    void OnPlayerDestroyed(const GameCore::Player::Instance * pPlayer);
};

} // namespace GameCore::Quests::Logic
