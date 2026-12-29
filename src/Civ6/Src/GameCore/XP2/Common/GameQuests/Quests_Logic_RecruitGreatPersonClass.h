#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Quests { class QuestData; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_BaseQuest.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Quests::Logic {

class RecruitGreatPersonClass : public GameCore::Quests::Logic::BaseQuest {
    GameCore::Message::Handle m_OnGreatPersonCreated;
public:
    // XP2 declaration 0x2c96940
    // XP2 declaration 0x2c969a0
    virtual ~RecruitGreatPersonClass();
    // XP2 declaration 0x2c97060
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2c96a50
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, ::String::Basic & sText) const;
    // XP2 declaration 0x2c96b40
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, ::String::Basic & sText) const;
    // XP2 declaration 0x2c969c0
    virtual void WriteParameterData(::Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c96a10
    virtual void ReadParameterData(::Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);
private:
    // XP2 declaration 0x2c96c40
    virtual void SubscribeToSignals_Impl();
    // XP2 declaration 0x2c96dc0
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c96e30
    virtual void StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor);
    // XP2 declaration 0x2c96f70
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c96f90
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c96ce0
    void OnGreatPersonCreated(GameCore::Unit::Instance * pkUnit, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes ePatronageYield, int iPatronagePercent);
    // XP2 declaration 0x2c96fa0
    bool IsClassValid(GameCore::PlayerTypes eActor, GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x2c96dd0
    bool IsAnyClassValid(GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c96ed0
    void FindValidClasses(GameCore::PlayerTypes eActor, GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1> & vCandidates);
};

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c97060
inline const char * RecruitGreatPersonClass::GetTypeName() const {
    return "QUEST_RECRUIT_GREAT_PERSON_CLASS";
}

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {
inline RecruitGreatPersonClass::~RecruitGreatPersonClass() {
    m_OnGreatPersonCreated.Unsubscribe();
}
}
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
namespace GameCore::Quests::Logic {
inline void RecruitGreatPersonClass::CancelQuest_Impl(GameCore::Quests::QuestData &) {}
}
