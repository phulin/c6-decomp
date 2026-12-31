#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ClearBarbarianCamp.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c95e50
void ClearBarbarianCamp::SubscribeToSignals_Impl() {
    auto& signals = Context::Globals::GetGame()->GetSignals();
    m_OnImprovementDestroyedByUnit = signals.OnImprovementDestroyedByUnit.Subscribe(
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
    return IsAnyCampNearClient(eClient) ? true : false;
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
#ifdef _MSC_VER
    const auto* player = Context::Globals::FindPlayer(eClient);
    if (!player) return false;
    const auto* city = player->GetCities().GetCapitalCity();
    const auto capital = !city ? PlotCoord() : city->GetLocation();
#else
    const auto capital = GetClientLocation(eClient);
#endif
    if (!capital.IsValid()) return false;
    return map->GetPlotDistance(capital, kCampLocation) <= GetMaximumCampDistance();
}

// Linux XP2 RVA 0x2c96030
bool ClearBarbarianCamp::IsAnyCampNearClient(PlayerTypes eClient) const {
    const auto* map = Context::Globals::GetMap();
    if (!map) return false;
    const auto camp = Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement();
    if (int(camp) == -1) return false;
#ifdef _MSC_VER
    const auto* player = Context::Globals::FindPlayer(eClient);
    if (!player) return false;
    const auto* city = player->GetCities().GetCapitalCity();
    const auto capital = !city ? PlotCoord() : city->GetLocation();
#else
    const auto capital = GetClientLocation(eClient);
#endif
    if (!capital.IsValid()) return false;
    bool found = false;
    map->IterateNeighbors(capital, GetMaximumCampDistance(), [&found, camp](const Map::Plot::Instance* plot) {
        if (plot->GetImprovementType() == camp) found = true;
    });
    return found;
}

// Linux XP2 RVA 0x2c960f0
void ClearBarbarianCamp::StartQuest_Impl(GameCore::Quests::QuestData &, GameCore::PlayerTypes, GameCore::PlayerTypes) {}

// Linux XP2 RVA 0x2c96120
void ClearBarbarianCamp::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {

ClearBarbarianCamp::~ClearBarbarianCamp() {
    m_OnImprovementDestroyedByUnit.Unsubscribe();
}

} // namespace GameCore::Quests::Logic
