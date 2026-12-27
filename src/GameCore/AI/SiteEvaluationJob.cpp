#include "GameCore/IndexList.inl"
#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "AutoVariable/ToString.inl"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include <algorithm>
#include "GameAttribute.inl"
#include "GameCore/AI/CityPlanner.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/SiteEvaluationJob.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Placement.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/IYieldManager1.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "String/Basic.hpp"
#include "Types/VectorLifetime.inl"
#include "au/GameCore/AI/SiteEvaluationJob.cpp.h"

#include <algorithm>

namespace GameCore { extern int NUM_YIELD_TYPES; }

// Linux XP2 RVA 0x21922a0
AutoVariableString& operator<<(AutoVariableString& saveTo, const GameCore::AI::SiteEvaluationJob& readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21922f0
AutoVariableString SiteEvaluationJob::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Player %d, Region %d, %s good spot %d %d", m_playerId, m_regionId,
                 m_hasGoodSpot ? "Has" : "Does not have", m_settleSpot.x, m_settleSpot.y);
    return text;
}

// Linux XP2 RVA 0x2192860
SiteEvaluationJob::SiteEvaluationJob()
    : m_playerId(PlayerTypes(-1)), m_scanSize(0), m_regionId(static_cast<IDType>(-1)), m_completed(false),
      m_planner(nullptr) {}

// Linux XP2 RVA 0x21928d0
// Linux XP2 RVA 0x2192930
SiteEvaluationJob::~SiteEvaluationJob() {
    Reset();
}

// Linux XP2 RVA 0x2192900
void SiteEvaluationJob::Reset() {
    m_results.clear();
    m_scanSize = 0;
    m_regionId = static_cast<IDType>(-1);
    m_hasGoodSpot = false;
    m_completed = false;
}

// Linux XP2 RVA 0x2192950
void SiteEvaluationJob::ResetTurn() {
    m_hasGoodSpot = false;
    m_completed = false;
}

// Linux XP2 RVA 0x2192960
void SiteEvaluationJob::Initialize(PlayerTypes owner, IDType regionId) {
    m_playerId = owner;
    const Map::Region::Instance* region = Context::Globals::GetMap()->GetRegions().Get(regionId);
    const auto resources = Definitions::GetResourceDefinitions().GetCount();
    const auto features = Definitions::GetFeatureDefinitions().GetCount();
    if (region && region->GetPlotCount() != m_scanSize) {
        Reset();
        m_scanSize = region->GetPlotCount();
        m_results.resize(m_scanSize);
        for (PlotEvaluation& evaluation : m_results) {
            evaluation.NumResourcesInnerRing.assign(resources, 0);
            evaluation.NumResources.assign(resources, 0);
            evaluation.NumFeatures.assign(features, 0);
        }
    }

    m_regionId = regionId;
    m_hasGoodSpot = false;
    m_planner = &Context::Globals::GetPlayer(owner).GetGrandStrategicAI().GetCityPlanner();
    for (PlotEvaluation& evaluation : m_results) evaluation.Reset();
}

// Linux XP2 RVA 0x2192b10
void SiteEvaluationJob::Execute(const uint32 threadId) {
    if (m_regionId != static_cast<IDType>(-1)) {
        const Map::IInstance* map = Context::Globals::GetMap();
        int numPlots = 0;
        for (int i = 0; i < map->GetPlotCount(); ++i) {
            const Map::Plot::Instance* plot = map->GetPlotUnchecked(i);
            if (plot && plot->GetRegion() && plot->GetRegion()->GetID() == m_regionId)
                EvaluatePlot(plot, m_results[numPlots++]);
        }
        for (int i = 0; i < numPlots; ++i)
            m_results[i].PlotScore = m_planner->ScorePlot(m_results[i], nullptr).Value();
    }

    // Linux XP2 RVA 0x2193ac0
    std::stable_sort(m_results.begin(), m_results.end(),
                     [](const PlotEvaluation& a, const PlotEvaluation& b) { return a.PlotScore > b.PlotScore; });
    if (m_results[0].IsValid && m_results[0].PlotScore >= FixedPoint(0)) {
        m_hasGoodSpot = true;
        m_settleSpot = m_results[0].Location;
    }
    m_completed = true;
}

// Linux XP2 RVA 0x2192d40
bool SiteEvaluationJob::EvaluatePlot(const Map::Plot::Instance* plot, PlotEvaluation& eval) const {
    eval.Reset();
    eval.Location = plot->GetLocation();
    eval.IsValid = true;
    if (eval.NumResources.size() == 0) return false;

    const Player::Instance& player = Context::Globals::GetPlayer(m_playerId);
    const auto& visibility = Context::Globals::GetPlayerVisibility(player.GetID());
    if (!plot || !visibility.IsRevealed(plot->GetLocation()) || !CanFoundCity(plot)) {
        eval.IsValid = false;
        return false;
    }

    if (plot->IsCoastalLand(-1)) eval.IsCoastal = true;
    if (plot->IsFreshWater()) eval.HasFreshWater = true;
    std::fill(eval.NumResourcesInnerRing.begin(), eval.NumResourcesInnerRing.end(), 0);
    std::fill(eval.NumResources.begin(), eval.NumResources.end(), 0);
    std::fill(eval.NumFeatures.begin(), eval.NumFeatures.end(), 0);

    const Map::IInstance* map = Context::Globals::GetMap();
    for (const City::Instance& city : player.GetCities().GetList())
        eval.MyNearestCity = map->GetPlotDistance(city.GetLocation(), plot->GetLocation());

    const int SCAN_RANGE = 5;
    for (int dx = -SCAN_RANGE; dx <= SCAN_RANGE; ++dx) {
        for (int dy = -SCAN_RANGE; dy <= SCAN_RANGE; ++dy) {
            const Map::Plot::Instance* cell =
                map->GetPlotFromDeltaWithRangeCheck(plot->GetLocation(), dx, dy, SCAN_RANGE);
            if (!cell || !visibility.IsRevealed(cell->GetLocation())) continue;
            const int distance = map->GetPlotDistance(plot->GetLocation(), cell->GetLocation());
            if (distance > SCAN_RANGE) continue;

            ++eval.NumTerrains[static_cast<int>(cell->GetTerrainType())];
            if (cell->GetOwner() != PlayerTypes(-1) && cell->GetOwner() != m_playerId) {
                if (cell->IsCity()) eval.NearestEnemyCity = std::min(distance, eval.NearestEnemyCity);
                continue;
            }
            if (distance == 0 || distance > Context::Globals::GetParameters()->CITY_MIN_RANGE()) continue;

            for (int yield = 0; yield < NUM_YIELD_TYPES; ++yield) {
                const int amount = CalculatePotentialYield(cell, static_cast<YieldTypes>(yield));
                eval.FullCityYield[yield] += amount;
                if (distance == 1) eval.InnerRingYield[yield] += amount;
            }

            const ResourceTypes resource = player.GetResources().GetVisibleResource(cell->GetResourceType());
            if (resource != ResourceTypes(-1)) {
                eval.NumResources[static_cast<int>(resource)] += cell->GetResourceCount();
                if (distance == 1) {
                    if (player.GetResources().GetResourceAmount(
                            resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) == 0)
                        ++eval.NewResourcesInInnerRing;
                    eval.NumResourcesInnerRing[static_cast<int>(resource)] += cell->GetResourceCount();
                }
            }

            const FeatureTypes feature = cell->GetFeatureType();
            if (distance <= 2 && feature != FeatureTypes(-1)) ++eval.NumFeatures[static_cast<int>(feature)];
        }
    }
    return true;
}

// Linux XP2 RVA 0x2193240
bool SiteEvaluationJob::CanFoundCity(const Map::Plot::Instance* plot) const {
    if (!plot) return false;
    return City::Placement::IsValidFoundLocation(m_playerId, plot->GetLocation());
}

// Linux XP2 RVA 0x2193280
int SiteEvaluationJob::CalculatePotentialYield(const Map::Plot::Instance* plot, YieldTypes yield) const {
    return plot->GetYield(yield, Context::Globals::GetPlayer(m_playerId).GetID(), true);
}

// Linux XP2 RVA 0x21932b0
int SiteEvaluationJob::GetBestImprovementFor(YieldTypes yield, const PlotCoord& coord, TerrainTypes terrain,
                                             FeatureTypes feature, ResourceTypes resource) const {
    int best = 0;
    const auto& improvementYields = Context::Globals::GetMap()->GetImprovementYields();
    if (resource != ResourceTypes(-1)) {
        for (const auto& improvement :
             Definitions::GetResourceDefinitions().At(static_cast<uint>(resource))->GetImprovementCollection()) {
            const auto type = static_cast<ImprovementTypes>(
                improvement->GetImprovementReference()->GetCollectionIndex());
            best = std::max(improvementYields.GetYieldFrom(type, yield, coord), best);
        }
    } else {
        for (const auto& improvement :
             Definitions::GetTerrainDefinitions().At(static_cast<uint>(terrain))->GetImprovementCollection()) {
            const auto type = static_cast<ImprovementTypes>(
                improvement->GetImprovementReference()->GetCollectionIndex());
            best = std::max(improvementYields.GetYieldFrom(type, yield, coord), best);
        }
    }
    return best;
}

// Linux XP2 RVA 0x21933d0
void SiteEvaluationJob::Log() const {
    const auto logId = Utilities::MakeHash("PLAYER_SETTLEMENT_ANALYSIS_LOG_ID");
    if (!Context::Globals::GetLogging()->GetTypeLevel(logId)) return;
    if (Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(logId)) {
        const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
        AutoVariableString innerYields;
        AutoVariableString totalYields;
        ::String::Basic terrains;
        ::String::Basic resourcesInner;
        ::String::Basic resourcesTotal;
        ::String::Basic features;
        terrains.Reserve(18 * 4);
        resourcesInner.Reserve(Definitions::GetResourceDefinitions().GetCount() * 4);
        resourcesTotal.Reserve(Definitions::GetResourceDefinitions().GetCount() * 4);
        features.Reserve(Definitions::GetFeatureDefinitions().GetCount() * 4);

        ::String::Basic item;
        for (const PlotEvaluation& evaluation : m_results) {
            innerYields << evaluation.InnerRingYield;
            totalYields << evaluation.FullCityYield;
            terrains.Empty();
            for (uint i = 0; i < 18; ++i) {
                item.Format("%d-", evaluation.NumTerrains[i]);
                terrains += item;
            }
            resourcesInner.Empty();
            resourcesTotal.Empty();
            for (uint i = 0; i < Definitions::GetResourceDefinitions().GetCount(); ++i) {
                item.Format("%d-", evaluation.NumResourcesInnerRing[i]);
                resourcesInner += item;
                item.Format("%d-", evaluation.NumResources[i]);
                resourcesTotal += item;
            }
            features.Empty();
            for (uint i = 0; i < Definitions::GetFeatureDefinitions().GetCount(); ++i) {
                item.Format("%d-", evaluation.NumFeatures[i]);
                features += item;
            }
            log->Message("%d, %d, %d, %d-%d, %s, %s, %s, %d, %d, %s, %s, %s, %d, %s, %s, %s", turn, m_playerId,
                         m_regionId, evaluation.Location.x, evaluation.Location.y, innerYields.c_str(),
                         totalYields.c_str(), terrains.c_str(), evaluation.MyNearestCity,
                         evaluation.NearestEnemyCity, evaluation.IsCoastal ? "True" : "False",
                         evaluation.HasFreshWater ? "True" : "False", evaluation.IsValid ? "True" : "False",
                         evaluation.NewResourcesInInnerRing, resourcesInner.c_str(), resourcesTotal.c_str(),
                         features.c_str());
        }
    }
}

} // namespace GameCore::AI
