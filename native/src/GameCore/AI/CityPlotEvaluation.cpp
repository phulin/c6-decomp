#include "GameCore/AI/CityEvaluationJob.hpp"
#include "GameCore/PlotCoord.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/CityPlotEvaluation.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAi.hpp"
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

// Linux XP2 RVA 0x1fe5020
const GameCore::AI::CityPlotInfo & CityPlotEvaluation::GetEvaluation() const { return m_evaluation; }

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
    bestImprovement = ImprovementTypes{-1};
    needsClearing = false;
    FixedPoint presentValue = ValueManager::INVALID_PV;
    const auto * plot = Context::Globals::GetMap()->GetPlot(m_plot);
    if (m_evaluation.CanBuildImprovement) {
        const int numImprovements = Definitions::GetImprovementDefinitions().GetCount();
        for (int improvement = 0; improvement < numImprovements; ++improvement) {
            const FixedPoint netValue = m_evaluation.ImprovementPresentValue[improvement];
            if (netValue >= FixedPoint(0) && netValue > presentValue) {
                bestImprovement = ImprovementTypes{improvement};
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
    auto curProductionDistrict = city->GetBuildQueue().GetCurrentProductionDistrict();
    info.HasImprovement = plot->GetImprovementType() != ImprovementTypes{-1};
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

    if (plot->GetOwner() != PlayerTypes{-1} &&
        plot->GetCityAttributes().GetOwningCity() != city->GetComponentID()) {
        info.CanPurchase = false;
        info.CanBuildDistrict = false;
        auto* districtValues = info.DistrictPresentValue;
        if (const int count = districts.GetCount(); count > 0) {
            int64_t remaining = static_cast<int64_t>(count) + 1;
            do { *districtValues++ = ValueManager::INVALID_PV; } while (--remaining > 1);
        }
        info.CanBuildImprovement = false;
        const Definition::ImprovementCollection& improvements = Definitions::GetImprovementDefinitions();
        auto* improvementValues = info.ImprovementPresentValue;
        if (const int count = improvements.GetCount(); count > 0) {
            int64_t remaining = static_cast<int64_t>(count) + 1;
            do { *improvementValues++ = ValueManager::INVALID_PV; } while (--remaining > 1);
        }
        const Definition::BuildingCollection& buildings = Definitions::GetBuildingDefinitions();
        info.CanPlaceBuilding = false;
        auto* buildingValues = info.BuildingAdjacencyBonuses;
        if (const int count = buildings.GetCount(); count > 0) {
            int64_t remaining = static_cast<int64_t>(count) + 1;
            do { *buildingValues++ = ValueManager::INVALID_PV; } while (--remaining > 1);
        }
        return;
    }

    if (plot->GetCityAttributes().GetDistrictType() != DistrictTypes{-1}) {
        info.HasDistrict = city->GetDistricts().GetDistrictAt(plot->GetIndex())->IsComplete() &&
            !city->GetDistricts().GetDistrictAt(plot->GetIndex())->IsPillaged();
    } else {
        info.HasDistrict = false;
    }

    if (info.HasDistrict || plot->IsImpassable() || plot->IsCanyon()) {
        if (info.CanBuildDistrict) {
            auto* values = info.DistrictPresentValue;
            if (const int count = districts.GetCount(); count > 0) {
                int64_t remaining = static_cast<int64_t>(count) + 1;
                do { *values++ = ValueManager::INVALID_PV; } while (--remaining > 1);
            }
        }
        info.CanBuildDistrict = false;
    } else {
        const auto& builder = map.GetImprovementBuilder();
        (void)map.GetImprovementYields();
        for (const auto& districtDef : districts) {
            const auto index = districtDef->GetCollectionIndex();
            const auto district = DistrictTypes{static_cast<int>(index)};
            bool canBuildDistrict = true;
            if (districtDef->IsOnePerCity() && city->GetDistricts().HasDistrict(district, false, false)) {
                const auto* existing = city->GetDistricts().GetDistrict(district, false);
                canBuildDistrict = existing->GetPlot() == plot;
            }
            bool modifiedValidFeature = city->GetBuildQueue().GetValidFeatureForDistrict(
                district, plot->GetFeatureType());
            if (!canBuildDistrict || districtDef->IsInternalOnly() ||
                cityPlanner->GetDistrictPreference(district) == BuildingPreference{-1} ||
                !player.GetDistricts().CanEverZone(district)) continue;
            if (plot->GetCityAttributes().GetDistrictType() != district && !builder.CanHaveDistrict(
                plot, district, m_cityId.GetPlayer(), true, true, true, modifiedValidFeature, city)) continue;

            info.CanBuildDistrict = true;
            int timeToTech = 0;
            if (districtDef->GetPrereqTechReference())
                timeToTech = player.GetResearchAI().EstimatedTurnsToResearch(
                    TechTypes{static_cast<int>(districtDef->GetPrereqTechReference()->GetCollectionIndex())});
            int timeToCivic = 0;
            if (districtDef->GetPrereqCivicReference())
                timeToCivic = player.GetCultureAI().EstimatedTimeToResearch(
                    CivicTypes{static_cast<int>(districtDef->GetPrereqCivicReference()->GetCollectionIndex())});
            const int timeToPrereq = std::max(timeToTech, timeToCivic);
            const int timeToBuild = city->GetBuildQueue().GetTurnsLeft(
                district, FeatureTypes{-1}, ResourceTypes{-1}, FixedPoint(0), plot);
            const int start = timeToBuild + timeToPrereq;
            if (start < 0) {
                info.DistrictPresentValue[districtDef->GetCollectionIndex()] = ValueManager::INVALID_PV;
                continue;
            }
            info.DistrictPresentValue[index] = ValueManager::NetValue(
                district, discount, start, standardHorizon, plot, *city);
            if (info.DistrictPresentValue[index] != ValueManager::INVALID_PV &&
                cityPlanner->GetDistrictPreference(district) == BuildingPreference{1})
                info.DistrictPresentValue[index] *= FixedPoint(1.5f);
        }

        info.NeighborCanHaveDistrict = false;
        for (int i = 0; i < 6; ++i) {
            const auto* neighbor = map.GetAdjacentPlot(m_plot, static_cast<DirectionTypes>(i));
            if (!neighbor || info.NeighborCanHaveDistrict) continue;
            const auto neighborDistrict = neighbor->GetCityAttributes().GetDistrictType();
            if (neighborDistrict != DistrictTypes{-1} || neighbor->IsCity() ||
                neighbor->IsImpassable() || neighbor->IsCanyon()) continue;
            if (neighbor->GetFeatureType() == FeatureTypes{-1} || Definitions::GetFeatureDefinitions().At(
                    static_cast<uint32_t>(neighbor->GetFeatureType()))->IsRemovable())
                info.NeighborCanHaveDistrict = true;
        }
    }

    if (plot->IsCity() && info.UnitPresentValue) {
        const auto& units = Definitions::GetUnitDefinitions();
        bool canTrainUnits = player.GetMilitaryAI().CanConstructUnits();
        for (const auto& unitDef : units) {
            const auto unit = UnitTypes{static_cast<int>(unitDef->GetCollectionIndex())};
            const auto unitIndex = static_cast<uint32_t>(unit);
            if (!canTrainUnits || !city->GetBuildQueue().CanTrain(
                    unit, true, nullptr, MilitaryFormationTypes{0}, true, false)) {
                info.UnitPresentValue[unitIndex] = ValueManager::INVALID_PV;
                continue;
            }

            int timeToTech = 0;
            if (unitDef->GetPrereqTechReference())
                timeToTech = 5 + player.GetResearchAI().EstimatedTurnsToResearch(
                    TechTypes{static_cast<int>(unitDef->GetPrereqTechReference()->GetCollectionIndex())});
            int timeToCivic = 0;
            if (unitDef->GetPrereqCivicReference())
                timeToCivic = 5 + player.GetCultureAI().EstimatedTimeToResearch(
                    CivicTypes{static_cast<int>(unitDef->GetPrereqCivicReference()->GetCollectionIndex())});
            int timeToPrereq = std::max(timeToTech, timeToCivic);
            for (const auto* prereqBldgRef : unitDef->GetPrereqBuildingCollection()) {
                if (!prereqBldgRef) continue;
                const auto prereqBuilding = BuildingTypes{static_cast<int>(prereqBldgRef->GetCollectionIndex())};
                int buildingDelay = 0;
                if (city->GetBuildings().HasBuilding(prereqBuilding)) {
                    if (city->GetBuildings().GetNumUnitsSupported(prereqBuilding) >= 0) {
                        if (city->GetBuildings().GetNumUnitsSupported(prereqBuilding) >
                                player.GetUnits().GetNumUnitsFromCity(unit, city->GetID()) &&
                            city->GetBuildings().GetFreeSlot(prereqBuilding) != -1) continue;
                        buildingDelay = -1;
                    }
                } else {
                    int techTurns = 0;
                    if (prereqBldgRef->GetPrereqTechReference())
                        techTurns = player.GetResearchAI().EstimatedTurnsToResearch(
                            TechTypes{static_cast<int>(prereqBldgRef->GetPrereqTechReference()->GetCollectionIndex())});
                    int civicTurns = 0;
                    if (prereqBldgRef->GetPrereqCivicReference())
                        civicTurns = player.GetCultureAI().EstimatedTimeToResearch(
                            CivicTypes{static_cast<int>(prereqBldgRef->GetPrereqCivicReference()->GetCollectionIndex())});
                    const int prerequisite = std::max(techTurns, civicTurns);
                    const int build = city->GetBuildQueue().GetTurnsLeft(
                        prereqBuilding, FixedPoint(0), FeatureTypes{-1}, ResourceTypes{-1});
                    buildingDelay = prerequisite + build;
                    if (curProductionBuilding != prereqBuilding)
                        buildingDelay += 10;
                }
                if (buildingDelay <= timeToPrereq) timeToPrereq = buildingDelay;
            }

            int timeToBuild = timeToPrereq;
            if (!unitDef->IsMustPurchase()) {
                const int production = city->GetBuildQueue().GetTurnsLeft(
                    unit, MilitaryFormationTypes{0}, FixedPoint(0));
                timeToBuild += production;
                if (cityIsProducingSomething && curProductionUnit != unit) timeToBuild += 10;
            }
            if (timeToBuild < 0) {
                info.UnitPresentValue[unitIndex] = ValueManager::INVALID_PV;
                continue;
            }
            info.UnitPresentValue[unitIndex] = ValueManager::Value(
                unit, discount, timeToBuild, standardHorizon, player, *city);
        }
    }

    if (plot->IsCity() && info.ProjectPresentValue) {
        const auto& projectModAnalysis = globalAi.GetProjectModifierAnalyzers();
        const auto& projects = Definitions::GetProjectDefinitions();
        for (const auto& projectDef : projects) {
            const auto index = projectDef->GetCollectionIndex();
            const auto project = ProjectTypes{static_cast<int>(index)};
            bool mayContinue = true;
            if (projectDef->GetMaxPlayerInstances().IsValid() &&
                player.GetStats().GetNumProjectsAdvanced(project) >= projectDef->GetMaxPlayerInstances().Get())
                mayContinue = false;
            const auto* const& xpDef = Definitions::GetProject_XP2Definitions().Find(projectDef->GetTypeHash());
            if (projectDef->IsUnlocksFromEffect() || (xpDef && xpDef->IsUnlocksFromEffect()))
                mayContinue = mayContinue && player.GetSpecialAllowedProject(project);
            if (mayContinue && projectDef->GetMaxPlayerInstances().IsValid()) {
                int numInstances = 0;
                for (const auto& otherCity : player.GetCities()) {
                    if (&otherCity != city && otherCity.GetBuildQueue().GetCurrentProductionProject() == project)
                        ++numInstances;
                }
                if (numInstances >= projectDef->GetMaxPlayerInstances().Get()) mayContinue = false;
            }
            bool hasAllPrereqs = true;
            if (projectDef->GetPrereqCivicReference())
                hasAllPrereqs = player.GetCulture().HasCivic(
                    CivicTypes{static_cast<int>(projectDef->GetPrereqCivicReference()->GetCollectionIndex())});
            if (hasAllPrereqs) {
                if (projectDef->GetPrereqTechReference())
                    hasAllPrereqs = player.GetTechs().HasTech(
                        TechTypes{static_cast<int>(projectDef->GetPrereqTechReference()->GetCollectionIndex())});
            }
            if (hasAllPrereqs) {
                if (projectDef->GetPrereqDistrictReference())
                    hasAllPrereqs = city->GetDistricts().GetNumDistrictsOfType(
                        DistrictTypes{static_cast<int>(projectDef->GetPrereqDistrictReference()->GetCollectionIndex())},
                        true, true) > 0;
            }
            if (hasAllPrereqs) {
                if (projectDef->GetRequiredBuildingReference())
                    hasAllPrereqs = city->GetBuildings().HasBuilding(BuildingTypes{
                        static_cast<int>(projectDef->GetRequiredBuildingReference()->GetCollectionIndex())});
            }
            if (hasAllPrereqs) {
                for (const auto* const& projectPrereq : projectDef->GetPrereqProjectCollectionReference()) {
                    if (!projectPrereq) continue;
                    const auto* requiredProject = projectPrereq->GetPrereqProjectReference();
                    if (!requiredProject || player.GetStats().GetNumProjectsAdvanced(
                            ProjectTypes{static_cast<int>(requiredProject->GetCollectionIndex())}) <= 0) {
                        hasAllPrereqs = false;
                        break;
                    }
                }
            }
            if (!mayContinue || !hasAllPrereqs) {
                info.ProjectPresentValue[index] = ValueManager::INVALID_PV;
                continue;
            }
            const int timeToBuild = city->GetBuildQueue().GetTurnsLeft(project, FixedPoint(0));
            info.ProjectPresentValue[index] = ValueManager::Value(
                project, discount, timeToBuild, standardHorizon, player, *city,
                &projectModAnalysis[index]);
            if (player.GetGrandStrategicAI().IsProjectFavored(project))
                info.ProjectPresentValue[index] *= FixedPoint(1.5f);
        }
    }

    info.CanPlaceBuilding = false;
    const Definition::BuildingCollection& buildings = Definitions::GetBuildingDefinitions();
    const auto& builder = map.GetImprovementBuilder();
    for (const auto& building : buildings) {
        auto buildingType = BuildingTypes{static_cast<int>(building->GetCollectionIndex())};
        const auto index = building->GetCollectionIndex();
        if (building->IsIsWonder() && !m_evaluateWonders) {
            info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
            continue;
        }
        if (building->IsRequiresPlacement()) {
            if (plot->IsCanyon() || plot->GetCityAttributes().GetWonderType() != BuildingTypes{-1}) {
                info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
                continue;
            }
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
            const auto* adjacent = building->GetAdjacentDistrictReference();
            int timeToDistrict = 0;
            if (adjacent && city->GetDistricts().GetNumDistrictsOfType(
                    DistrictTypes{static_cast<int>(building->GetAdjacentDistrictReference()->GetCollectionIndex())},
                    false, true) <= 0) {
                if (adjacent->IsRequiresPopulation() &&
                    city->GetDistricts().GetNumAllowedDistricts() >=
                        city->GetDistricts().GetNumDistricts(true, false, true, false, false)) {
                    info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
                    continue;
                }
                const auto district = DistrictTypes{static_cast<int>(adjacent->GetCollectionIndex())};
                const int turns = city->GetBuildQueue().GetTurnsLeft(
                    district, FeatureTypes{-1}, ResourceTypes{-1}, FixedPoint(0), nullptr);
                int tech = 0;
                if (const auto* prereq = adjacent->GetPrereqTechReference())
                    tech = player.GetResearchAI().EstimatedTurnsToResearch(TechTypes{static_cast<int>(prereq->GetCollectionIndex())});
                int civic = 0;
                if (const auto* prereq = adjacent->GetPrereqCivicReference())
                    civic = player.GetCultureAI().EstimatedTimeToResearch(CivicTypes{static_cast<int>(prereq->GetCollectionIndex())});
                timeToDistrict = turns + std::max(tech, civic);
                if (city->GetBuildQueue().GetCurrentProductionDistrict() != district) timeToDistrict += 10;
            }
            if (!builder.CanHaveWonder(plot, buildingType, m_cityId.GetPlayer(), true, true, true,
                    building->GetAdjacentDistrictReference() == nullptr, false, city)) {
                info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
                continue;
            }
            int tech = 0;
            if (building->GetPrereqTechReference())
                tech = player.GetResearchAI().EstimatedTurnsToResearch(
                    TechTypes{static_cast<int>(building->GetPrereqTechReference()->GetCollectionIndex())});
            int civic = 0;
            if (building->GetPrereqCivicReference())
                civic = player.GetCultureAI().EstimatedTimeToResearch(
                    CivicTypes{static_cast<int>(building->GetPrereqCivicReference()->GetCollectionIndex())});
            const int turns = city->GetBuildQueue().GetTurnsLeft(
                buildingType, FixedPoint(0), FeatureTypes{-1}, ResourceTypes{-1});
            const int timeToBuild = timeToDistrict + std::max(tech, civic) + turns;
            if (timeToBuild < 0) {
                info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
                continue;
            }
            info.CanPlaceBuilding = true;
            info.BuildingAdjacencyBonuses[index] = ValueManager::NetValue(
                buildingType, discount, timeToBuild, longHorizon, player, *city, plot->GetLocation());
            continue;
        }

        if (!plot->IsCity() || !(city->GetLocation() == m_plot) ||
            !player.GetCities().CanEverConstruct(buildingType)) {
            info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
            continue;
        }
        Requirements::Results canBuild;
        city->GetBuildQueue().CanConstruct(buildingType, canBuild, false, false, false, false, false);
        if (canBuild.FullFailure) {
            info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
            continue;
        }
        int tech = 0;
        if (building->GetPrereqTechReference())
            tech = player.GetResearchAI().EstimatedTurnsToResearch(
                TechTypes{static_cast<int>(building->GetPrereqTechReference()->GetCollectionIndex())});
        int civic = 0;
        if (building->GetPrereqCivicReference())
            civic = player.GetCultureAI().EstimatedTimeToResearch(
                CivicTypes{static_cast<int>(building->GetPrereqCivicReference()->GetCollectionIndex())});
        int timeToPrereq = std::max(tech, civic);
        if (const auto* adjacent = building->GetPrereqDistrictReference()) {
            const auto district = DistrictTypes{static_cast<int>(
                building->GetPrereqDistrictReference()->GetCollectionIndex())};
            if (city->GetDistricts().GetNumDistrictsOfType(district, true, true) <= 0) {
                const int turns = city->GetBuildQueue().GetTurnsLeft(
                    DistrictTypes{static_cast<int>(building->GetPrereqDistrictReference()->GetCollectionIndex())},
                    FeatureTypes{-1}, ResourceTypes{-1}, FixedPoint(0), nullptr);
                int techTurns = 0;
                if (const auto* prereq = adjacent->GetPrereqTechReference())
                    techTurns = player.GetResearchAI().EstimatedTurnsToResearch(TechTypes{static_cast<int>(prereq->GetCollectionIndex())});
                int civicTurns = 0;
                if (const auto* prereq = adjacent->GetPrereqCivicReference())
                    civicTurns = player.GetCultureAI().EstimatedTimeToResearch(CivicTypes{static_cast<int>(prereq->GetCollectionIndex())});
                timeToPrereq += turns + std::max(techTurns, civicTurns);
                if (curProductionDistrict != DistrictTypes{static_cast<int>(
                        building->GetPrereqDistrictReference()->GetCollectionIndex())}) timeToPrereq += 10;
            }
        }
        const int buildingTurns = city->GetBuildQueue().GetTurnsLeft(
            buildingType, FixedPoint(0), FeatureTypes{-1}, ResourceTypes{-1});
        int timeToBuild = timeToPrereq + buildingTurns;
        if (cityIsProducingSomething &&
            city->GetBuildQueue().GetCurrentProductionBuilding() != buildingType) timeToBuild += 10;
        for (const auto* prereqBldgRef : building->GetPrereqBuildingCollection()) {
            if (!prereqBldgRef || city->GetBuildings().HasBuilding(
                    BuildingTypes{static_cast<int>(prereqBldgRef->GetCollectionIndex())})) continue;
            const auto prereqBuilding = BuildingTypes{static_cast<int>(prereqBldgRef->GetCollectionIndex())};
            int prereqTech = 0;
            if (prereqBldgRef->GetPrereqTechReference())
                prereqTech = player.GetResearchAI().EstimatedTurnsToResearch(
                    TechTypes{static_cast<int>(prereqBldgRef->GetPrereqTechReference()->GetCollectionIndex())});
            int prereqCivic = 0;
            if (prereqBldgRef->GetPrereqCivicReference())
                prereqCivic = player.GetCultureAI().EstimatedTimeToResearch(
                    CivicTypes{static_cast<int>(prereqBldgRef->GetPrereqCivicReference()->GetCollectionIndex())});
            timeToBuild += std::max(prereqTech, prereqCivic);
            timeToBuild += city->GetBuildQueue().GetTurnsLeft(
                prereqBuilding, FixedPoint(0), FeatureTypes{-1}, ResourceTypes{-1});
        }
        if (timeToBuild < 0) {
            info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
            continue;
        }
        info.CanPlaceBuilding = true;
        info.BuildingAdjacencyBonuses[index] = ValueManager::NetValue(
            buildingType, discount, timeToBuild, standardHorizon, player, *city, PlotCoord{});
    }

    if (!plot->IsCity() && plot->GetCityAttributes().GetDistrictType() == DistrictTypes{-1} &&
        plot->GetCityAttributes().GetWonderType() == BuildingTypes{-1} && !plot->IsCanyon()) {
        const auto& mapBuilder = map.GetImprovementBuilder();
        const auto& bonuses = map.GetImprovementYields();
        (void)bonuses;
        const Definition::ImprovementCollection& improvements = Definitions::GetImprovementDefinitions();
        const auto owner = city->GetOwner();
        info.CanBuildImprovement = false;
        for (const auto& improvementDef : improvements) {
            const auto index = improvementDef->GetCollectionIndex();
            auto improvement = ImprovementTypes{static_cast<int>(index)};
            if (!mapBuilder.CanBuildImprovement(improvement, owner, UnitTypes{-1}, true) ||
                !mapBuilder.CanHaveImprovement(plot, improvement, owner, true)) {
                info.ImprovementPresentValue[index] = ValueManager::INVALID_PV;
                continue;
            }
            info.CanBuildImprovement = true;
            int timeToTech = 0;
            if (improvementDef->GetPrereqTechReference())
                timeToTech = player.GetResearchAI().EstimatedTurnsToResearch(
                    TechTypes{static_cast<int>(improvementDef->GetPrereqTechReference()->GetCollectionIndex())});
            int timeToCivic = 0;
            if (improvementDef->GetPrereqCivicReference())
                timeToCivic = player.GetCultureAI().EstimatedTimeToResearch(
                    CivicTypes{static_cast<int>(improvementDef->GetPrereqCivicReference()->GetCollectionIndex())});
            const int timeToPrereq = std::max(timeToTech, timeToCivic);
            if (timeToPrereq < 0) {
                info.ImprovementPresentValue[index] = ValueManager::INVALID_PV;
                continue;
            }
            info.ImprovementPresentValue[index] = ValueManager::NetValue(
                improvement, discount, timeToPrereq, standardHorizon, plot, *city);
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
