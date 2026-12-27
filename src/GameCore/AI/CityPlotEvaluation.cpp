#include "GameCore/AI/CityPlotEvaluation.inl"
#include "GameCore/Definition/ImprovementBuild.inl"
#include <algorithm>
#include "GameCore/AI/CityEvaluationJob.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/CityPlotEvaluation.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAiProjectModifiers.inl"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fd58e0
CityPlotEvaluation::CityPlotEvaluation() : m_index(-1) {}

// Linux XP2 RVA 0x1fe59a0
GameCore::AI::CityPlotReservationInfo & CityPlotEvaluation::GetReservation() { return *m_evaluation.Reservation; }

// Linux XP2 RVA 0x1fd5910
void CityPlotEvaluation::Initialize(const City::Instance * city, int plotIndex, int dataIndex,
    FixedPoint * districtInfo, FixedPoint * buildingInfo, FixedPoint * improvementInfo,
    FixedPoint * unitInfo, FixedPoint * projectInfo, CityPlotReservationInfo * reservationInfo) {
    m_index = plotIndex;
    m_cityId = city->GetComponentID();
    Context::Globals::GetGame()->GetMap();
    const auto * plot = City::CityHexspace::GetPlotFromCityIndex(city, plotIndex);
    if (plot) {
        m_plot = plot->GetLocation();
        m_evaluation.Location = m_plot;
    }

    const uint numDistricts = Definitions::GetDistrictDefinitions().GetCount();
    m_evaluation.DistrictPresentValue = districtInfo + numDistricts * dataIndex;
    const uint numBuildings = Definitions::GetBuildingDefinitions().GetCount();
    m_evaluation.BuildingAdjacencyBonuses = buildingInfo + numBuildings * dataIndex;
    const uint numImprovements = Definitions::GetImprovementDefinitions().GetCount();
    m_evaluation.ImprovementPresentValue = improvementInfo + numImprovements * dataIndex;
    const uint numUnits = Definitions::GetUnitDefinitions().GetCount();
    if (plotIndex == 0) {
        m_evaluation.UnitPresentValue = unitInfo;
        m_evaluation.ProjectPresentValue = projectInfo;
    }
    m_evaluation.Reservation = reservationInfo + dataIndex;
    const auto level = Context::Globals::GetPlayer(city->GetOwner()).GetLevel();
    m_evaluateWonders = Definitions::GetCivilizationLevelDefinitions().Find(
        static_cast<uint32_t>(level))->IsCanBuildWonders();
    (void)numUnits;
}

// Linux XP2 RVA 0x1fd5a60
void CityPlotEvaluation::FindNeighbors(
    const ::Types::Vector<CityPlotEvaluation, ::Types::LinearAlloc::Default<1, 0>> & evaluators) {
    const auto * map = Context::Globals::GetMap();
    int curNeighbor = 0;
    // Linux XP2 RVA 0x1fe0e90
    auto setNeighbors = [this, &curNeighbor, &evaluators](const Map::Plot::Instance * plot) {
        CityPlotEvaluation * const self = this;
        if (plot->GetLocation() == self->m_plot) return;
        const auto * const pEvaluators = &evaluators;
        auto it = pEvaluators->begin();
        const auto end = pEvaluators->end();
        for (; it != end; ++it) {
            if (it->GetEvaluation().Location == plot->GetLocation()) break;
        }
        if (it == end) {
            self->m_evaluation.Neighbors[curNeighbor++] = -1;
        } else {
            self->m_evaluation.Neighbors[curNeighbor++] = static_cast<short>(it - evaluators.data());
        }
    };
    map->IterateNeighbors(m_evaluation.Location, 1, setNeighbors);
}

// Linux XP2 RVA 0x1fd5b30
FixedPoint CityPlotEvaluation::BestNetPresentValue(
    int, ImprovementTypes & bestImprovement, bool & needsClearing) const {
    bestImprovement = static_cast<ImprovementTypes>(-1);
    needsClearing = false;
    FixedPoint presentValue = ValueManager::INVALID_PV;
    const auto * plot = Context::Globals::GetMap()->GetPlot(m_plot);
    if (m_evaluation.CanBuildImprovement) {
        const int numImprovements = Definitions::GetImprovementDefinitions().GetCount();
        for (int improvement = 0; improvement < numImprovements; ++improvement) {
            const FixedPoint netValue = m_evaluation.ImprovementPresentValue[improvement];
            if (netValue >= FixedPoint(0) && netValue > presentValue) {
                bestImprovement = static_cast<ImprovementTypes>(improvement);
                presentValue = netValue;
            }
        }
    }
    const auto & builder = Context::Globals::GetMap()->GetImprovementBuilder();
    const int improvement = static_cast<int>(bestImprovement);
    if (improvement != -1 && !builder.CanHaveImprovement(
            plot, bestImprovement, plot->GetOwner(), false))
        needsClearing = true;
    return presentValue;
}

// Linux XP2 RVA 0x1fd3c40
void CityPlotEvaluation::Execute(const uint32_t) {
    if (!m_plot.IsValid()) return;

    const int SWITCH_DELAY = 10;
    uint numYields = Definitions::GetYieldDefinitions().GetCount();
    auto& info = m_evaluation;
    info.Location = m_plot;

    if (!info.Revealed) {
        const auto& playerVis = Context::Globals::GetPlayerVisibility(m_cityId.GetPlayer());
        if (!playerVis.IsRevealed(m_plot)) return;
        info.Revealed = true;
    }

    auto* game = Context::Globals::GetGame();
    const auto& map = game->GetMap();
    const auto* plot = map.GetPlot(m_plot);
    const auto* city = City::CManager::GetCity(m_cityId);
    const auto* const& cityPlanner = city->GetCityBuildAI().GetCityPlanner();
    const Definition::DistrictCollection& districts = Definitions::GetDistrictDefinitions();
    const auto& player = Context::Globals::GetPlayer(city->GetOwner());
    const auto discount = player.GetGrandStrategicAI().GetPlayerDiscount();
    const auto& globalAi = Context::Globals::GetGame()->GetGlobalAi();
    int standardHorizon = globalAi.GetHorizon(ValueHorizon::STANDARD);
    int longHorizon = globalAi.GetHorizon(ValueHorizon::LONG);
    info.Owned = plot->GetOwner() == m_cityId.GetPlayer();
    info.Worked = plot->IsBeingWorked();
    info.Resource = Context::Globals::GetPlayer(m_cityId.GetPlayer()).GetResources().GetVisibleResource(
        plot->GetResourceType());
    info.Feature = plot->GetFeatureType();
    bool cityIsProducingSomething = !city->GetBuildQueue().IsEmpty();
    auto curProductionUnit = city->GetBuildQueue().GetCurrentProductionUnit();
    auto curProductionBuilding = city->GetBuildQueue().GetCurrentProductionBuilding();
    [[maybe_unused]] auto curProductionDistrict = city->GetBuildQueue().GetCurrentProductionDistrict();
    info.HasImprovement = plot->GetImprovementType() != static_cast<ImprovementTypes>(-1);
    if (info.HasImprovement) info.HasPillagedImprovement = plot->IsImprovementPillaged();

    if (info.Owned) {
        info.CanPurchase = false;
    } else {
        for (int i = 0; i < 6; ++i) {
            const auto* neighbor = map.GetAdjacentPlot(m_plot, static_cast<DirectionTypes>(i));
            if (neighbor && neighbor->GetOwner() == m_cityId.GetPlayer()) {
                info.CanPurchase = true;
                break;
            }
        }
    }

    if (plot->GetOwner() != static_cast<PlayerTypes>(-1) &&
        plot->GetCityAttributes().GetOwningCity() != city->GetComponentID()) {
        info.CanPurchase = false;
        info.CanBuildDistrict = false;
        std::fill_n(info.DistrictPresentValue, static_cast<ptrdiff_t>(districts.GetCount()), ValueManager::INVALID_PV);
        info.CanBuildImprovement = false;
        std::fill_n(info.ImprovementPresentValue, static_cast<ptrdiff_t>(Definitions::GetImprovementDefinitions().GetCount()),
            ValueManager::INVALID_PV);
        info.CanPlaceBuilding = false;
        std::fill_n(info.BuildingAdjacencyBonuses, static_cast<ptrdiff_t>(Definitions::GetBuildingDefinitions().GetCount()),
            ValueManager::INVALID_PV);
        return;
    }

    info.HasDistrict = plot->GetCityAttributes().GetDistrictType() != static_cast<DistrictTypes>(-1) &&
        city->GetDistricts().GetDistrictAt(plot->GetIndex())->IsComplete() &&
        !city->GetDistricts().GetDistrictAt(plot->GetIndex())->IsPillaged();

    if (info.HasDistrict || plot->IsImpassable() || plot->IsCanyon()) {
        if (info.CanBuildDistrict)
            std::fill_n(info.DistrictPresentValue, static_cast<ptrdiff_t>(districts.GetCount()), ValueManager::INVALID_PV);
        info.CanBuildDistrict = false;
    } else {
        const auto& builder = map.GetImprovementBuilder();
        (void)map.GetImprovementYields();
        for (const auto& districtDef : districts) {
            const int index = static_cast<int>(districtDef->GetCollectionIndex());
            const auto district = static_cast<DistrictTypes>(index);
            bool canBuildDistrict = !districtDef->IsOnePerCity() ||
                !city->GetDistricts().HasDistrict(district, false, false) ||
                city->GetDistricts().GetDistrict(district, false)->GetPlot() == plot;
            bool modifiedValidFeature = city->GetBuildQueue().GetValidFeatureForDistrict(
                district, plot->GetFeatureType());
            if (canBuildDistrict && !districtDef->IsInternalOnly() &&
                cityPlanner->GetDistrictPreference(district) != static_cast<BuildingPreference>(-1) &&
                player.GetDistricts().CanEverZone(district) &&
                (plot->GetCityAttributes().GetDistrictType() == district || builder.CanHaveDistrict(
                    plot, district, m_cityId.GetPlayer(), true, true, true, modifiedValidFeature, city))) {
                info.CanBuildDistrict = true;
                int timeToTech = districtDef->GetPrereqTechReference()
                    ? player.GetResearchAI().EstimatedTurnsToResearch(
                        static_cast<TechTypes>(static_cast<int>(districtDef->GetPrereqTechReference()->GetCollectionIndex())))
                    : 0;
                int timeToCivic = districtDef->GetPrereqCivicReference()
                    ? player.GetCultureAI().EstimatedTimeToResearch(
                        static_cast<CivicTypes>(static_cast<int>(districtDef->GetPrereqCivicReference()->GetCollectionIndex())))
                    : 0;
                int timeToPrereq = timeToTech > timeToCivic ? timeToTech : timeToCivic;
                timeToPrereq += city->GetBuildQueue().GetTurnsLeft(
                    district, static_cast<FeatureTypes>(-1), static_cast<ResourceTypes>(-1), FixedPoint(0), plot);
                if (timeToPrereq < 0) {
                    info.DistrictPresentValue[index] = ValueManager::INVALID_PV;
                } else {
                    info.DistrictPresentValue[index] = ValueManager::NetValue(
                        district, discount, timeToPrereq, standardHorizon, plot, *city);
                    if (cityPlanner->GetDistrictPreference(district) == static_cast<BuildingPreference>(1))
                        info.DistrictPresentValue[index] *= FixedPoint(1.5f);
                }
            } else {
                info.DistrictPresentValue[index] = ValueManager::INVALID_PV;
            }
        }

        info.NeighborCanHaveDistrict = false;
        for (int i = 0; i < 6; ++i) {
            const auto* neighbor = map.GetAdjacentPlot(m_plot, static_cast<DirectionTypes>(i));
            if (!neighbor || info.NeighborCanHaveDistrict) continue;
            const auto neighborDistrict = neighbor->GetCityAttributes().GetDistrictType();
            if (neighborDistrict != static_cast<DistrictTypes>(-1) || neighbor->IsCity() ||
                neighbor->IsImpassable() || neighbor->IsCanyon()) continue;
            if (neighbor->GetFeatureType() == static_cast<FeatureTypes>(-1) || Definitions::GetFeatureDefinitions().At(
                    static_cast<uint32_t>(neighbor->GetFeatureType()))->IsRemovable())
                info.NeighborCanHaveDistrict = true;
        }
    }

    if (plot->IsCity() || plot->GetCityAttributes().GetDistrictType() != static_cast<DistrictTypes>(-1) ||
        plot->GetCityAttributes().GetWonderType() != static_cast<BuildingTypes>(-1) || plot->IsCanyon()) {
        info.CanBuildImprovement = false;
    } else {
        const auto& mapBuilder = map.GetImprovementBuilder();
        const auto& bonuses = map.GetImprovementYields();
        (void)bonuses;
        const Definition::ImprovementCollection& improvements = Definitions::GetImprovementDefinitions();
        const auto owner = city->GetOwner();
        info.CanBuildImprovement = false;
        for (const auto& improvementDef : improvements) {
            const int index = static_cast<int>(improvementDef->GetCollectionIndex());
            auto improvement = static_cast<ImprovementTypes>(index);
            if (mapBuilder.CanBuildImprovement(improvement, owner, static_cast<UnitTypes>(-1), true) &&
                mapBuilder.CanHaveImprovement(plot, improvement, owner, true)) {
                info.CanBuildImprovement = true;
                int timeToTech = improvementDef->GetPrereqTechReference()
                    ? player.GetResearchAI().EstimatedTurnsToResearch(
                        static_cast<TechTypes>(static_cast<int>(improvementDef->GetPrereqTechReference()->GetCollectionIndex())))
                    : 0;
                int timeToCivic = improvementDef->GetPrereqCivicReference()
                    ? player.GetCultureAI().EstimatedTimeToResearch(
                        static_cast<CivicTypes>(static_cast<int>(improvementDef->GetPrereqCivicReference()->GetCollectionIndex())))
                    : 0;
                const int timeToPrereq = (timeToTech > timeToCivic ? timeToTech : timeToCivic);
                if (timeToPrereq < 0) {
                    info.ImprovementPresentValue[index] = ValueManager::INVALID_PV;
                    continue;
                }
                info.ImprovementPresentValue[index] = ValueManager::NetValue(
                    improvement, discount, timeToPrereq, standardHorizon, plot, *city);
            } else {
                info.ImprovementPresentValue[improvementDef->GetCollectionIndex()] = ValueManager::INVALID_PV;
            }
        }
    }

    if (plot->IsCity() && info.UnitPresentValue) {
        const auto& units = Definitions::GetUnitDefinitions();
        bool canTrainUnits = player.GetMilitaryAI().CanConstructUnits();
        for (const auto& unitDef : units) {
            const auto unit = static_cast<UnitTypes>(static_cast<int>(unitDef->GetCollectionIndex()));
            const auto unitIndex = static_cast<int>(unit);
            if (canTrainUnits && city->GetBuildQueue().CanTrain(
                    unit, true, nullptr, static_cast<MilitaryFormationTypes>(0), true, false)) {
                int timeToTech = unitDef->GetPrereqTechReference()
                    ? 5 + player.GetResearchAI().EstimatedTurnsToResearch(
                        static_cast<TechTypes>(static_cast<int>(unitDef->GetPrereqTechReference()->GetCollectionIndex())))
                    : 0;
                int timeToCivic = unitDef->GetPrereqCivicReference()
                    ? 5 + player.GetCultureAI().EstimatedTimeToResearch(
                        static_cast<CivicTypes>(static_cast<int>(unitDef->GetPrereqCivicReference()->GetCollectionIndex())))
                    : 0;
                int timeToPrereq = (timeToTech > timeToCivic ? timeToTech : timeToCivic);
                int prereqBuildingTime = 0;
                for (const auto* const& prereqBldgRef : unitDef->GetPrereqBuildingCollection()) {
                    if (!prereqBldgRef) continue;
                    const auto prereqBuilding = static_cast<BuildingTypes>(static_cast<int>(prereqBldgRef->GetCollectionIndex()));
                    int buildingDelay = 0;
                    if (!city->GetBuildings().HasBuilding(prereqBuilding)) {
                        int techTurns = prereqBldgRef->GetPrereqTechReference()
                            ? 5 + player.GetResearchAI().EstimatedTurnsToResearch(
                                static_cast<TechTypes>(static_cast<int>(prereqBldgRef->GetPrereqTechReference()->GetCollectionIndex())))
                            : 0;
                        int civicTurns = prereqBldgRef->GetPrereqCivicReference()
                            ? 5 + player.GetCultureAI().EstimatedTimeToResearch(
                                static_cast<CivicTypes>(static_cast<int>(prereqBldgRef->GetPrereqCivicReference()->GetCollectionIndex())))
                            : 0;
                        const int prerequisite = (techTurns > civicTurns ? techTurns : civicTurns);
                        const int build = city->GetBuildQueue().GetTurnsLeft(
                            static_cast<BuildingTypes>(static_cast<int>(prereqBldgRef->GetCollectionIndex())),
                            FixedPoint(0), static_cast<FeatureTypes>(-1), static_cast<ResourceTypes>(-1));
                        buildingDelay = prerequisite + build;
                        if (curProductionBuilding != static_cast<BuildingTypes>(static_cast<int>(prereqBldgRef->GetCollectionIndex())))
                            buildingDelay += SWITCH_DELAY;
                    } else {
                        if (city->GetBuildings().GetNumUnitsSupported(prereqBuilding) < 0) {
                            prereqBuildingTime = 0;
                            break;
                        }
                        if (player.GetUnits().GetNumUnitsFromCity(unit, city->GetID()) >=
                                city->GetBuildings().GetNumUnitsSupported(prereqBuilding) ||
                            city->GetBuildings().GetFreeSlot(prereqBuilding) == -1)
                            buildingDelay = -1;
                    }
                    prereqBuildingTime = std::min(prereqBuildingTime, buildingDelay);
                }

                int timeToBuild = timeToPrereq + prereqBuildingTime;
                if (timeToBuild >= 0 && !unitDef->IsMustPurchase()) {
                    const int production = city->GetBuildQueue().GetTurnsLeft(
                        unit, static_cast<MilitaryFormationTypes>(0), FixedPoint(0));
                    timeToBuild += production;
                    if (cityIsProducingSomething && curProductionUnit != unit) timeToBuild += SWITCH_DELAY;
                }
                if (timeToBuild < 0) {
                    info.UnitPresentValue[unitIndex] = ValueManager::INVALID_PV;
                    continue;
                }
                info.UnitPresentValue[unitIndex] = ValueManager::Value(
                    unit, discount, timeToBuild, standardHorizon, player, *city);
            } else {
                info.UnitPresentValue[unitIndex] = ValueManager::INVALID_PV;
            }
        }
    }

    if (plot->IsCity() && info.ProjectPresentValue) {
        const auto& projectModAnalysis = globalAi.GetProjectModifierAnalyzers();
        const auto& projects = Definitions::GetProjectDefinitions();
        for (const auto& projectDef : projects) {
            const int index = static_cast<int>(projectDef->GetCollectionIndex());
            const auto project = static_cast<ProjectTypes>(index);
            bool hasAllPrereqs = false;
            if (!projectDef->GetMaxPlayerInstances().IsValid() ||
                player.GetStats().GetNumProjectsAdvanced(project) < projectDef->GetMaxPlayerInstances().Get()) {
                bool mayContinue = true;
                const auto* const& xpDef = Definitions::GetProject_XP2Definitions().Find(projectDef->GetTypeHash());
                if (projectDef->IsUnlocksFromEffect() || (xpDef && xpDef->IsUnlocksFromEffect()))
                    mayContinue = player.GetSpecialAllowedProject(project);
                if (projectDef->GetMaxPlayerInstances().IsValid()) {
                    int numInstances = 0;
                    for (const auto& otherCity : player.GetCities()) {
                        if (&otherCity != city && otherCity.GetBuildQueue().GetCurrentProductionProject() == project)
                            ++numInstances;
                    }
                    if (numInstances >= projectDef->GetMaxPlayerInstances().Get()) mayContinue = false;
                }
                if (mayContinue &&
                    (!projectDef->GetPrereqCivicReference() || player.GetCulture().HasCivic(static_cast<CivicTypes>(static_cast<int>(projectDef->GetPrereqCivicReference()->GetCollectionIndex())))) &&
                    (!projectDef->GetPrereqTechReference() || player.GetTechs().HasTech(static_cast<TechTypes>(static_cast<int>(projectDef->GetPrereqTechReference()->GetCollectionIndex())))) &&
                    (!projectDef->GetPrereqDistrictReference() || city->GetDistricts().GetNumDistrictsOfType(
                        static_cast<DistrictTypes>(static_cast<int>(projectDef->GetPrereqDistrictReference()->GetCollectionIndex())),
                        true, true) > 0) &&
                    (!projectDef->GetRequiredBuildingReference() || city->GetBuildings().HasBuilding(static_cast<BuildingTypes>(static_cast<int>(projectDef->GetRequiredBuildingReference()->GetCollectionIndex()))))) {
                    bool hasAllProjectPrereqs = true;
                    for (const auto* const& projectPrereq : projectDef->GetPrereqProjectCollectionReference()) {
                        if (projectPrereq && player.GetStats().GetNumProjectsAdvanced(static_cast<ProjectTypes>(static_cast<int>(
                                projectPrereq->GetPrereqProjectReference()->GetCollectionIndex()))) == 0) {
                            hasAllProjectPrereqs = false;
                            break;
                        }
                    }
                    hasAllPrereqs = hasAllProjectPrereqs;
                }
            }
            if (hasAllPrereqs) {
                const int timeToBuild = city->GetBuildQueue().GetTurnsLeft(project, FixedPoint(0));
                info.ProjectPresentValue[index] = ValueManager::Value(
                    project, discount, timeToBuild, standardHorizon, player, *city,
                    &projectModAnalysis[index]);
                if (player.GetGrandStrategicAI().IsProjectFavored(project))
                    info.ProjectPresentValue[index] *= FixedPoint(1.5f);
            } else {
                info.ProjectPresentValue[index] = ValueManager::INVALID_PV;
            }
        }
    }

    if ((!plot->IsCity() && plot->GetCityAttributes().GetDistrictType() != static_cast<DistrictTypes>(-1)) ||
        plot->GetCityAttributes().GetWonderType() != static_cast<BuildingTypes>(-1) || plot->IsCanyon()) {
        info.CanPlaceBuilding = false;
        return;
    }
    const auto& builder = map.GetImprovementBuilder();
    const Definition::BuildingCollection& buildings = Definitions::GetBuildingDefinitions();
    info.CanPlaceBuilding = false;
    for (const auto& building : buildings) {
        const int index = static_cast<int>(building->GetCollectionIndex());
        const auto buildingType = static_cast<BuildingTypes>(index);
        if (building->IsIsWonder() && !m_evaluateWonders) {
            info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
            continue;
        }
        if (!building->IsRequiresPlacement()) {
            info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
            if (!(city->GetLocation() == m_plot) || !player.GetCities().CanEverConstruct(buildingType))
                continue;
            Requirements::Results canBuild;
            city->GetBuildQueue().CanConstruct(buildingType, canBuild, false, false, false, false, false);
            if (canBuild.FullFailure) continue;
            int tech = building->GetPrereqTechReference()
                ? player.GetResearchAI().EstimatedTurnsToResearch(
                    static_cast<TechTypes>(static_cast<int>(building->GetPrereqTechReference()->GetCollectionIndex())))
                : 0;
            int civic = building->GetPrereqCivicReference()
                ? player.GetCultureAI().EstimatedTimeToResearch(
                    static_cast<CivicTypes>(static_cast<int>(building->GetPrereqCivicReference()->GetCollectionIndex())))
                : 0;
            int timeToPrereq = (tech > civic ? tech : civic);
            if (building->GetPrereqDistrictReference() &&
                city->GetDistricts().GetNumDistrictsOfType(static_cast<DistrictTypes>(static_cast<int>(
                    building->GetPrereqDistrictReference()->GetCollectionIndex())), true, true) == 0) {
                timeToPrereq += city->GetBuildQueue().GetTurnsLeft(
                    static_cast<DistrictTypes>(static_cast<int>(building->GetPrereqDistrictReference()->GetCollectionIndex())),
                    static_cast<FeatureTypes>(-1), static_cast<ResourceTypes>(-1), FixedPoint(0), nullptr);
                if (city->GetBuildQueue().GetCurrentProductionDistrict() != static_cast<DistrictTypes>(static_cast<int>(
                        building->GetPrereqDistrictReference()->GetCollectionIndex())))
                    timeToPrereq += SWITCH_DELAY;
            }
            const int buildingTurns = city->GetBuildQueue().GetTurnsLeft(
                buildingType, FixedPoint(0), static_cast<FeatureTypes>(-1), static_cast<ResourceTypes>(-1));
            int timeToBuild = timeToPrereq + buildingTurns;
            if (cityIsProducingSomething &&
                city->GetBuildQueue().GetCurrentProductionBuilding() != buildingType) timeToBuild += SWITCH_DELAY;
            for (const auto* const& prereqBldgRef : building->GetPrereqBuildingCollection()) {
                if (!prereqBldgRef || city->GetBuildings().HasBuilding(
                        static_cast<BuildingTypes>(static_cast<int>(prereqBldgRef->GetCollectionIndex())))) continue;
                int prereqTech = prereqBldgRef->GetPrereqTechReference()
                    ? player.GetResearchAI().EstimatedTurnsToResearch(
                        static_cast<TechTypes>(static_cast<int>(prereqBldgRef->GetPrereqTechReference()->GetCollectionIndex())))
                    : 0;
                int prereqCivic = prereqBldgRef->GetPrereqCivicReference()
                    ? player.GetCultureAI().EstimatedTimeToResearch(
                        static_cast<CivicTypes>(static_cast<int>(prereqBldgRef->GetPrereqCivicReference()->GetCollectionIndex())))
                    : 0;
                timeToBuild += (prereqTech > prereqCivic ? prereqTech : prereqCivic);
                timeToBuild += city->GetBuildQueue().GetTurnsLeft(
                    static_cast<BuildingTypes>(static_cast<int>(prereqBldgRef->GetCollectionIndex())),
                    FixedPoint(0), static_cast<FeatureTypes>(-1), static_cast<ResourceTypes>(-1));
            }
            if (timeToBuild < 0) {
                info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
            } else {
                info.BuildingAdjacencyBonuses[index] = ValueManager::NetValue(
                    buildingType, discount, timeToBuild, standardHorizon, player, *city, PlotCoord{});
            }
        } else {
            if (building->GetMaxWorldInstances() > 0 &&
                City::Manager::GetNumBuildings(buildingType) >= building->GetMaxWorldInstances()) {
                info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
                continue;
            }
            if (building->GetMaxPlayerInstances() > 0 &&
                player.GetCities().GetNumBuildings(buildingType) >= building->GetMaxPlayerInstances()) {
                info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
                continue;
            }
            bool enforceAdjacentDistrict = true;
            int timeToDistrict = 0;
            if (building->GetAdjacentDistrictReference()) {
                enforceAdjacentDistrict = false;
                const auto district = static_cast<DistrictTypes>(static_cast<int>(
                    building->GetAdjacentDistrictReference()->GetCollectionIndex()));
                if (city->GetDistricts().GetNumDistrictsOfType(district, false, true) <= 0) {
                    if (building->GetAdjacentDistrictReference()->IsRequiresPopulation() &&
                        city->GetDistricts().GetNumAllowedDistricts() >=
                            city->GetDistricts().GetNumDistricts(true, false, true, false, false)) {
                        info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
                        continue;
                    }
                    timeToDistrict = city->GetBuildQueue().GetTurnsLeft(
                        district, static_cast<FeatureTypes>(-1), static_cast<ResourceTypes>(-1), FixedPoint(0), nullptr);
                    const auto* const& districtDef = districts.At(static_cast<uint32_t>(district));
                    int tech = districtDef->GetPrereqTechReference()
                        ? player.GetResearchAI().EstimatedTurnsToResearch(static_cast<TechTypes>(static_cast<int>(
                            districtDef->GetPrereqTechReference()->GetCollectionIndex())))
                        : 0;
                    int civic = districtDef->GetPrereqCivicReference()
                        ? player.GetCultureAI().EstimatedTimeToResearch(static_cast<CivicTypes>(static_cast<int>(
                            districtDef->GetPrereqCivicReference()->GetCollectionIndex())))
                        : 0;
                    timeToDistrict += (tech > civic ? tech : civic);
                }
            }
            if (builder.CanHaveWonder(plot, buildingType, m_cityId.GetPlayer(), true, true, true,
                    enforceAdjacentDistrict, false, city)) {
                int tech = building->GetPrereqTechReference()
                    ? player.GetResearchAI().EstimatedTurnsToResearch(
                        static_cast<TechTypes>(static_cast<int>(building->GetPrereqTechReference()->GetCollectionIndex())))
                    : 0;
                int civic = building->GetPrereqCivicReference()
                    ? player.GetCultureAI().EstimatedTimeToResearch(
                        static_cast<CivicTypes>(static_cast<int>(building->GetPrereqCivicReference()->GetCollectionIndex())))
                    : 0;
                const int timeToPrereq = timeToDistrict + (tech > civic ? tech : civic);
                const int turns = city->GetBuildQueue().GetTurnsLeft(
                    buildingType, FixedPoint(0), static_cast<FeatureTypes>(-1), static_cast<ResourceTypes>(-1));
                const int timeToBuild = timeToPrereq + turns;
                if (timeToBuild < 0)
                    info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
                else
                    info.BuildingAdjacencyBonuses[index] = ValueManager::NetValue(
                        buildingType, discount, timeToBuild, longHorizon, player, *city, plot->GetLocation());
                info.CanPlaceBuilding = true;
            } else {
                info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
            }
        }
    }

    (void)numYields;
}

// Linux XP2 RVA 0x1fd3bf0
void CityEvaluationJob::Execute(const uint32 threadId) {
    if (m_evaluations) {
        for (auto & evaluation : *m_evaluations) {
            evaluation.Execute(threadId);
        }
        m_isUpdated = true;
    }
}

} // namespace GameCore::AI
