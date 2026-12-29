#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Quests { class QuestData; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_BaseQuest.h"

namespace GameCore::Quests::Logic {

class ConvertCapitalToReligion : public GameCore::Quests::Logic::BaseQuest {
    GameCore::Message::Handle m_OnCityChangesReligionHandle;
public:
    // XP2 declaration 0x2c964a0
    // XP2 declaration 0x2c96500
    virtual ~ConvertCapitalToReligion();
    // XP2 declaration 0x2c96810
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2c96520
    virtual void WriteParameterData(::Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c96560
    virtual void ReadParameterData(::Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);
private:
    // XP2 declaration 0x2c96590
    virtual void SubscribeToSignals_Impl();
    // XP2 declaration 0x2c966f0
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c96770
    virtual void StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor);
    // XP2 declaration 0x2c967a0
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c967c0
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c96650
    void OnCityChangesReligion(const GameCore::City::Instance * pCity, GameCore::ReligionTypes eOldReligion, GameCore::ReligionTypes eNewReligion);
};

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c96810
inline const char * ConvertCapitalToReligion::GetTypeName() const {
    return "QUEST_CONVERT_CAPITAL_TO_RELIGION";
}

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {
inline ConvertCapitalToReligion::~ConvertCapitalToReligion() {
    m_OnCityChangesReligionHandle.Unsubscribe();
}
}
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
namespace GameCore::Quests::Logic {
inline void ConvertCapitalToReligion::CancelQuest_Impl(GameCore::Quests::QuestData &) {}
}
