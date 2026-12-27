#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustBuildingProductionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/BuildingPlacement.inl"
#include "GameCore/Definition/BuildingPrerequisites.inl"
#include "GameCore/Definition/Civic.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/DistrictPrerequisites.inl"
#include "GameCore/Definition/Technology.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/AdjustBuildingProductionEffect.cpp.h"

#include <algorithm>

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20bdc00
GameEffectAnalysis::AnalysisData* AdjustBuildingProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex(
        "BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    const auto district = processor.GetDefinitionIndex(
        "DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    if (building == UINT32_MAX && district == UINT32_MAX) return nullptr;
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        499, 0x33, 0) BuildingProductionData;
    data->m_multiplier = float(amount) * 0.01f;
    data->m_building = BuildingTypes(int(building));
    data->m_district = DistrictTypes(int(district));
    if (building != UINT32_MAX) {
        const auto* row = Definitions::GetBuildingDefinitions().At(building);
        int requiredDistrict = -1;
        if (row->GetPrereqDistrictReference())
            requiredDistrict = row->GetPrereqDistrictReference()->GetCollectionIndex();
        data->m_requiredDistrict = DistrictTypes(requiredDistrict);
        int requiredTech = -1;
        if (row->GetPrereqTechReference())
            requiredTech = row->GetPrereqTechReference()->GetCollectionIndex();
        data->m_requiredTech = TechTypes(requiredTech);
        int requiredCivic = -1;
        if (row->GetPrereqCivicReference())
            requiredCivic = row->GetPrereqCivicReference()->GetCollectionIndex();
        data->m_requiredCivic = CivicTypes(requiredCivic);
        data->m_requiresPlacement = row->IsRequiresPlacement();
        data->m_alreadyBuilt = row->GetMaxWorldInstances() > 0 &&
            City::Manager::GetNumBuildings(data->m_building) >= row->GetMaxWorldInstances();
    } else if (district != UINT32_MAX) {
        const auto* row = Definitions::GetDistrictDefinitions().At(district);
        data->m_requiredDistrict = DistrictTypes(-1);
        int requiredTech = -1;
        if (row->GetPrereqTechReference())
            requiredTech = row->GetPrereqTechReference()->GetCollectionIndex();
        data->m_requiredTech = TechTypes(requiredTech);
        int requiredCivic = -1;
        if (row->GetPrereqCivicReference())
            requiredCivic = row->GetPrereqCivicReference()->GetCollectionIndex();
        data->m_requiredCivic = CivicTypes(requiredCivic);
        data->m_alreadyBuilt = false;
        data->m_requiresPlacement = true;
    }
    return data;
}

// Linux XP2 RVA 0x20bdf20
bool AdjustBuildingProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const BuildingProductionData*>(baseData);
    if (!data || !analysis.Player) return false;
    if (!analysis.City) return true;

    if (data->m_building != BuildingTypes(-1) &&
        !analysis.City->GetBuildings().HasBuilding(data->m_building)) {
        if (data->m_alreadyBuilt) return true;
        if (data->m_requiredDistrict != DistrictTypes(-1) &&
            !analysis.City->GetDistricts().HasDistrict(data->m_requiredDistrict, false, false)) return true;
        if (data->m_requiresPlacement &&
            !analysis.City->GetCityBuildAI().GetBestLocationFor(data->m_building, nullptr, nullptr)) return true;

        int turnsToPrereq = analysis.Player->GetResearchAI().EstimatedTurnsToResearch(data->m_requiredTech);
        const int turnsToCivic = analysis.Player->GetCultureAI().EstimatedTimeToResearch(data->m_requiredCivic);
        if (turnsToPrereq < turnsToCivic) turnsToPrereq = turnsToCivic;
        if (analysis.StartTurn + turnsToPrereq >= analysis.TimeHorizon) return true;

        const int turnsToBuildWithout = analysis.City->GetBuildQueue().GetTurnsLeft(
            data->m_building, FixedPoint{0}, FeatureTypes(-1), ResourceTypes(-1));
        const int turnsToBuildWith = analysis.City->GetBuildQueue().GetTurnsLeft(
            data->m_building, data->m_multiplier, FeatureTypes(-1), ResourceTypes(-1));
        const int endTurn = std::min(
            analysis.StartTurn + turnsToPrereq + turnsToBuildWith, analysis.TimeHorizon);
        const FixedPoint baseOdds = analysis.City->GetCityBuildAI().OddsOfBuilding(
            data->m_building, analysis.TimeHorizon);
        const FixedPoint cost = Definitions::GetBuildingDefinitions()
            .At(static_cast<unsigned int>(data->m_building))->GetCost();
        const FixedPoint perTurnBonus = cost * FixedPoint{turnsToBuildWithout - turnsToBuildWith} /
            FixedPoint{std::max(1, int(unsigned(turnsToBuildWithout) * unsigned(turnsToBuildWith)))};
        const FixedPoint normalBonus = ValueManager::DiscountIncomeStream(
            perTurnBonus, FixedPoint{analysis.DiscountRate}, endTurn) -
            ValueManager::DiscountIncomeStream(
                perTurnBonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn + turnsToPrereq);
        const FixedPoint value = ValueManager::NormalizeYields(
            normalBonus, YIELD_PRODUCTION, nullptr);
        analysis.ExpectedBonusValue += value.AsInt();
        return true;
    }

    if (data->m_district == DistrictTypes(-1) ||
        analysis.City->GetDistricts().HasDistrict(data->m_district, false, true)) return true;

    int turnsToPrereq = analysis.Player->GetResearchAI().EstimatedTurnsToResearch(data->m_requiredTech);
    const int turnsToCivic = analysis.Player->GetCultureAI().EstimatedTimeToResearch(data->m_requiredCivic);
    if (turnsToPrereq < turnsToCivic) turnsToPrereq = turnsToCivic;
    if (analysis.StartTurn + turnsToPrereq >= analysis.TimeHorizon) return true;

    int turnsToBuildWithout = analysis.City->GetBuildQueue().GetTurnsLeft(
        data->m_district, FeatureTypes(-1), ResourceTypes(-1), FixedPoint{0}, nullptr);
    if (turnsToBuildWithout <= 0) turnsToBuildWithout = 1;
    int turnsToBuildWith = analysis.City->GetBuildQueue().GetTurnsLeft(
        data->m_district, FeatureTypes(-1), ResourceTypes(-1), data->m_multiplier, nullptr);
    if (turnsToBuildWith <= 0) turnsToBuildWith = 1;
    const int endTurn = std::min(
        analysis.StartTurn + turnsToPrereq + turnsToBuildWith, analysis.TimeHorizon);
    const FixedPoint cost = analysis.Player->GetDistricts().GetCost(data->m_district);
    const FixedPoint perTurnBonus = cost * FixedPoint{turnsToBuildWithout - turnsToBuildWith} /
        FixedPoint{int(std::max(1u, unsigned(turnsToBuildWithout) * unsigned(turnsToBuildWith)))};
    const FixedPoint normalBonus = ValueManager::DiscountIncomeStream(
        perTurnBonus, FixedPoint{analysis.DiscountRate}, endTurn) -
        ValueManager::DiscountIncomeStream(
            perTurnBonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn + turnsToPrereq);
    const FixedPoint value = ValueManager::NormalizeYields(
        normalBonus, YIELD_PRODUCTION, nullptr);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
