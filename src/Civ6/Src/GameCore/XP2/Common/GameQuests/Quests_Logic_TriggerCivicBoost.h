#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameCore::Quests { class QuestData; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_BaseQuest.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Quests::Logic {

class TriggerCivicBoost : public GameCore::Quests::Logic::BaseQuest {
    GameCore::Message::Handle m_OnCivicCulturevated;
    GameCore::Message::Handle m_OnCivicBoosted;
public:
    // XP2 declaration 0x2c98cc0
    // XP2 declaration 0x2c98d30
    virtual ~TriggerCivicBoost();
    // XP2 declaration 0x2c99440
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2c98de0
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, ::String::Basic & sText) const;
    // XP2 declaration 0x2c98ed0
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, ::String::Basic & sText) const;
    // XP2 declaration 0x2c98d50
    virtual void WriteParameterData(::Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c98da0
    virtual void ReadParameterData(::Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);
private:
    // XP2 declaration 0x2c98fc0
    virtual void SubscribeToSignals_Impl();
    // XP2 declaration 0x2c991e0
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c99250
    virtual void StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor);
    // XP2 declaration 0x2c99380
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c993a0
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c990c0
    void OnCivicCulturevated(GameCore::Player::Instance * pPlayer, GameCore::CivicTypes eCivic);
    // XP2 declaration 0x2c99150
    void OnCivicBoosted(GameCore::Player::Instance * pPlayer, GameCore::CivicTypes eCivic);
    // XP2 declaration 0x2c993b0
    bool IsBoostValid(GameCore::PlayerTypes eActor, GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2c991f0
    bool IsAnyBoostValid(GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c992f0
    void FindValidBoosts(GameCore::PlayerTypes eActor, GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1> & vCandidates);
};

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c99440
inline const char * TriggerCivicBoost::GetTypeName() const {
    return "QUEST_TRIGGER_CIVIC_BOOST";
}

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {
inline TriggerCivicBoost::~TriggerCivicBoost() {
    m_OnCivicCulturevated.Unsubscribe();
    m_OnCivicBoosted.Unsubscribe();
}
}
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
namespace GameCore::Quests::Logic {
inline void TriggerCivicBoost::CancelQuest_Impl(GameCore::Quests::QuestData &) {}
}
