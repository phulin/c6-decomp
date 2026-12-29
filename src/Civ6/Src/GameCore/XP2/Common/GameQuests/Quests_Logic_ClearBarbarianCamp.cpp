#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ClearBarbarianCamp.parts/ClearBarbarianCamp.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "au/GameCore/Quests/Logic/ClearBarbarianCamp.cpp.h"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c95e50
void ClearBarbarianCamp::SubscribeToSignals_Impl() {
    m_OnImprovementDestroyedByUnit = Context::Globals::GetGame()->GetSignals().OnImprovementDestroyedByUnit.Subscribe(
        Message::Slot(this, &ClearBarbarianCamp::OnImprovementDestroyedByUnit));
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
    if (int(camp) == -1 || eImprovement != camp) return;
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
