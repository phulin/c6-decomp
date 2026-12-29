#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameCore::Quests { class QuestData; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_BaseQuest.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Quests::Logic {

class TriggerTechBoost : public GameCore::Quests::Logic::BaseQuest {
    GameCore::Message::Handle m_OnTechnologyResearched;
    GameCore::Message::Handle m_OnTechnologyBoosted;
public:
    // XP2 declaration 0x2c995f0
    // XP2 declaration 0x2c99660
    virtual ~TriggerTechBoost();
    // XP2 declaration 0x2c99da0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2c99710
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, ::String::Basic & sText) const;
    // XP2 declaration 0x2c99800
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, ::String::Basic & sText) const;
    // XP2 declaration 0x2c99680
    virtual void WriteParameterData(::Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c996d0
    virtual void ReadParameterData(::Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);
private:
    // XP2 declaration 0x2c998f0
    virtual void SubscribeToSignals_Impl();
    // XP2 declaration 0x2c99b40
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c99bb0
    virtual void StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor);
    // XP2 declaration 0x2c99ce0
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c99d00
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c999f0
    void OnTechnologyResearched(GameCore::Player::Instance * pPlayer, GameCore::TechTypes eTech);
    // XP2 declaration 0x2c99a80
    void OnTechnologyBoosted(GameCore::Player::Instance * pPlayer, GameCore::TechTypes eTech);
    // XP2 declaration 0x2c99d10
    bool IsBoostValid(GameCore::PlayerTypes eActor, GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2c99b50
    bool IsAnyBoostValid(GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c99c50
    void FindValidBoosts(GameCore::PlayerTypes eActor, GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1> & vCandidates);
};

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c99da0
inline const char * TriggerTechBoost::GetTypeName() const {
    return "QUEST_TRIGGER_TECH_BOOST";
}

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {
inline TriggerTechBoost::~TriggerTechBoost() {
    m_OnTechnologyResearched.Unsubscribe();
    m_OnTechnologyBoosted.Unsubscribe();
}
}
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
namespace GameCore::Quests::Logic {
inline void TriggerTechBoost::CancelQuest_Impl(GameCore::Quests::QuestData &) {}
}
