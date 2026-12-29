#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::Quests { class QuestData; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_BaseQuest.h"

namespace GameCore::Quests::Logic {

class ClearBarbarianCamp : public GameCore::Quests::Logic::BaseQuest {
    GameCore::Message::Handle m_OnImprovementDestroyedByUnit;
public:
    // XP2 declaration 0x2c95dd0
    // XP2 declaration 0x2c95e30
    virtual ~ClearBarbarianCamp();
    // XP2 declaration 0x2c96350
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2c96360
    virtual void WriteParameterData(::Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c96370
    virtual void ReadParameterData(::Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);
private:
    // XP2 declaration 0x2c95e50
    virtual void SubscribeToSignals_Impl();
    // XP2 declaration 0x2c96020
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c960f0
    virtual void StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor);
    // XP2 declaration 0x2c96100
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c96120
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c95ef0
    void OnImprovementDestroyedByUnit(GameCore::ImprovementTypes eImprovement, const GameCore::Unit::Instance * pUnit);
    // XP2 declaration 0x2c961a0
    int GetMaximumCampDistance() const;
    // XP2 declaration 0x2c961b0
    GameCore::PlotCoord GetClientLocation(GameCore::PlayerTypes eClient) const;
    // XP2 declaration 0x2c96130
    bool IsCampNearClient(GameCore::PlayerTypes eClient, GameCore::PlotCoord kCampLocation) const;
    // XP2 declaration 0x2c96030
    bool IsAnyCampNearClient(GameCore::PlayerTypes eClient) const;
};

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c96350
inline const char * ClearBarbarianCamp::GetTypeName() const {
    return "QUEST_CLEAR_BARBARIAN_CAMP";
}

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {
inline ClearBarbarianCamp::~ClearBarbarianCamp() {
    m_OnImprovementDestroyedByUnit.Unsubscribe();
}
}
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
namespace GameCore::Quests::Logic {
inline void ClearBarbarianCamp::StartQuest_Impl(GameCore::Quests::QuestData &, GameCore::PlayerTypes, GameCore::PlayerTypes) {}
}
namespace GameCore::Quests::Logic {
inline void ClearBarbarianCamp::CancelQuest_Impl(GameCore::Quests::QuestData &) {}
}
namespace GameCore::Quests::Logic {
inline void ClearBarbarianCamp::WriteParameterData(::Serialization::OStream &, const GameCore::Quests::QuestData &) {}
}
namespace GameCore::Quests::Logic {
inline void ClearBarbarianCamp::ReadParameterData(::Serialization::IStream &, GameCore::Quests::QuestData &) {}
}
