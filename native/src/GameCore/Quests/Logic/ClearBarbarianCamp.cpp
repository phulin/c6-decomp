#include "GameCore/Player/Influence.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Quests/Logic/ClearBarbarianCamp.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Quests/Manager.inl"
#include "GameCore/Quests/QuestData.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c95e50
void ClearBarbarianCamp::SubscribeToSignals_Impl() {
    m_OnImprovementDestroyedByUnit = Context::Globals::GetGame()->GetSignals().OnImprovementDestroyedByUnit.Subscribe(
        Message::Slot(this, &ClearBarbarianCamp::OnImprovementDestroyedByUnit));
}

// Linux XP2 RVA 0x2c960f0
void ClearBarbarianCamp::StartQuest_Impl(GameCore::Quests::QuestData &, GameCore::PlayerTypes, GameCore::PlayerTypes) {}

// Linux XP2 RVA 0x2c96120
void ClearBarbarianCamp::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c96350
const char * ClearBarbarianCamp::GetTypeName() const {
    return "QUEST_CLEAR_BARBARIAN_CAMP";
}

// Linux XP2 RVA 0x2c96360
void ClearBarbarianCamp::WriteParameterData(::Serialization::OStream &, const GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c96370
void ClearBarbarianCamp::ReadParameterData(::Serialization::IStream &, GameCore::Quests::QuestData &) {}


// Linux XP2 RVA 0x2c95dd0
// Linux XP2 RVA 0x2c95e30
ClearBarbarianCamp::~ClearBarbarianCamp() {
    m_OnImprovementDestroyedByUnit.Unsubscribe();
}

// Linux XP2 RVA 0x2c96100
void ClearBarbarianCamp::CompleteQuest_Impl(Quests::QuestData & kQuestData) {
    Context::Globals::EditPlayer(kQuestData.m_eActor).EditInfluence().GiveFreeTokenToPlayer(kQuestData.m_eClient);
}

// Linux XP2 RVA 0x2c961a0
int ClearBarbarianCamp::GetMaximumCampDistance() const {
    return 5;
}

// Linux XP2 RVA 0x2c96020
bool ClearBarbarianCamp::IsValidToStartQuest_Impl(PlayerTypes eClient, PlayerTypes eActor) const {
    return IsAnyCampNearClient(eClient);
}

// Linux XP2 RVA 0x2c95ef0
void ClearBarbarianCamp::OnImprovementDestroyedByUnit(ImprovementTypes eImprovement, const Unit::Instance * pUnit) {
    const auto camp = Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement();
    if (int(camp) == -1 || camp != eImprovement) return;
    const auto location = pUnit->GetLocation();
    if (!location.IsValid()) return;
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType != GetType()) continue;
        if (pUnit->GetOwner() == q.m_eActor && IsCampNearClient(q.m_eClient, location))
            CompleteQuest(q);
        else if (!IsAnyCampNearClient(q.m_eClient))
            CancelQuest(q);
    }
}

// Linux XP2 RVA 0x2c961b0
PlotCoord ClearBarbarianCamp::GetClientLocation(PlayerTypes eClient) const {
    const auto* capital = Context::Globals::GetPlayer(eClient).GetCities().GetCapitalCity();
    return capital ? capital->GetLocation() : PlotCoord();
}

// Linux XP2 RVA 0x2c96130
bool ClearBarbarianCamp::IsCampNearClient(PlayerTypes eClient, PlotCoord kCampLocation) const {
    const auto* map = Context::Globals::GetMap();
    if (!map) return false;
    const auto camp = Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement();
    if (int(camp) == -1) return false;
    const auto capital = GetClientLocation(eClient);
    if (!capital.IsValid()) return false;
    return map->GetPlotDistance(capital, kCampLocation) <= GetMaximumCampDistance();
}

// Linux XP2 RVA 0x2c96030
bool ClearBarbarianCamp::IsAnyCampNearClient(PlayerTypes eClient) const {
    const auto* map = Context::Globals::GetMap();
    if (!map) return false;
    const auto camp = Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement();
    if (int(camp) == -1) return false;
    const auto capital = GetClientLocation(eClient);
    if (!capital.IsValid()) return false;
    bool found = false;
    map->IterateNeighbors(capital, GetMaximumCampDistance(), [&found, camp](const Map::Plot::Instance* plot) {
        if (plot->GetImprovementType() == camp) found = true;
    });
    return found;
}

} // namespace GameCore::Quests::Logic
