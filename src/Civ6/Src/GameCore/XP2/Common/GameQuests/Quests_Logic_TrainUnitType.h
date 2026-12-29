#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Player { class Instance; }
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

class TrainUnitType : public GameCore::Quests::Logic::BaseQuest {
    GameCore::Message::Handle m_OnUnitCreated;
    GameCore::Message::Handle m_OnTechnologyResearched;
    GameCore::Message::Handle m_OnCivicCulturevated;
public:
    // XP2 declaration 0x2c97c30
    // XP2 declaration 0x2c97cd0
    virtual ~TrainUnitType();
    // XP2 declaration 0x2c986e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2c97d80
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, ::String::Basic & sText) const;
    // XP2 declaration 0x2c97e70
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, ::String::Basic & sText) const;
    // XP2 declaration 0x2c97cf0
    virtual void WriteParameterData(::Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c97d40
    virtual void ReadParameterData(::Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);
private:
    // XP2 declaration 0x2c97f60
    virtual void SubscribeToSignals_Impl();
    // XP2 declaration 0x2c982e0
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c98350
    virtual void StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor);
    // XP2 declaration 0x2c98480
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c984a0
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c980e0
    void OnUnitCreated(GameCore::Unit::Instance * pUnit, const GameCore::City::Instance * pCity);
    // XP2 declaration 0x2c98180
    void OnTechnologyResearched(GameCore::Player::Instance * pPlayer, GameCore::TechTypes eTech);
    // XP2 declaration 0x2c98230
    void OnCivicCulturevated(GameCore::Player::Instance * pPlayer, GameCore::CivicTypes eCivic);
    // XP2 declaration 0x2c984b0
    bool IsUnitUpgradeAvailable(GameCore::PlayerTypes eActor, GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2c98630
    bool IsUnitValid(GameCore::PlayerTypes eActor, GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2c982f0
    bool IsAnyUnitValid(GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c983f0
    void FindValidUnits(GameCore::PlayerTypes eActor, GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1> & vCandidates);
};

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c986e0
inline const char * TrainUnitType::GetTypeName() const {
    return "QUEST_TRAIN_UNIT_TYPE";
}

} // namespace GameCore::Quests::Logic
