#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::District { class Instance; }
namespace GameCore::Quests { class QuestData; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_BaseQuest.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Quests::Logic {

class ZoneDistrictType : public GameCore::Quests::Logic::BaseQuest {
    GameCore::Message::Handle m_OnDistrictConstructed;
public:
    // XP2 declaration 0x2c99f50
    // XP2 declaration 0x2c99fb0
    virtual ~ZoneDistrictType();
    // XP2 declaration 0x2c9a640
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2c9a060
    virtual void GetName(const GameCore::Quests::QuestData & kQuestData, ::String::Basic & sText) const;
    // XP2 declaration 0x2c9a150
    virtual void GetDescription(const GameCore::Quests::QuestData & kQuestData, ::String::Basic & sText) const;
    // XP2 declaration 0x2c99fd0
    virtual void WriteParameterData(::Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c9a020
    virtual void ReadParameterData(::Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);
private:
    // XP2 declaration 0x2c9a240
    virtual void SubscribeToSignals_Impl();
    // XP2 declaration 0x2c9a380
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c9a3f0
    virtual void StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor);
    // XP2 declaration 0x2c9a520
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c9a540
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c9a2e0
    void OnDistrictConstructed(GameCore::District::Instance * pDistrict, bool bOriginalConstruction);
    // XP2 declaration 0x2c9a550
    bool IsDistrictValid(GameCore::PlayerTypes eActor, GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2c9a390
    bool IsAnyDistrictValid(GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c9a490
    void FindValidDistricts(GameCore::PlayerTypes eActor, GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1> & vCandidates);
};

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c9a640
inline const char * ZoneDistrictType::GetTypeName() const {
    return "QUEST_ZONE_DISTRICT_TYPE";
}

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {
inline ZoneDistrictType::~ZoneDistrictType() {
    m_OnDistrictConstructed.Unsubscribe();
}
}
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
namespace GameCore::Quests::Logic {
inline void ZoneDistrictType::CancelQuest_Impl(GameCore::Quests::QuestData &) {}
}
