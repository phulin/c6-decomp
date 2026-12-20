#include "GameCore/AI/AdjustDiplomaticBuildingFavorPerTurnEffect.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c71b0
GameEffectAnalysis::AnalysisData* AdjustDiplomaticBuildingFavorPerTurnEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (building == UINT32_MAX || !amount) return nullptr;
    auto data = std::make_unique<BuildingFavorPerTurnData>();
    data->m_amount = amount;
    data->m_building = BuildingTypes{int(building)};
    return data.release();
}

// Linux XP2 RVA 0x20c72e0
bool AdjustDiplomaticBuildingFavorPerTurnEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const BuildingFavorPerTurnData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto* cities = analysis.Player->GetCities();
    if (!cities) return false;
    for (const auto& [id, city] : cities->GetList()) {
        if (data->m_building == BuildingTypes{-1} || !city.GetBuildings().HasBuilding(int(data->m_building))) continue;
        const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_DIPLOMATIC_FAVOR")};
        const auto income = ValueManager::NormalizePseudoYields(FixedPoint{data->m_amount}, yield, analysis.Player, PlayerTypes{-1});
        Simulation::YieldAnalysis::AddIncome(analysis, income);
    }
    return true;
}

// Linux XP2 RVA 0x20de8d0
AdjustDiplomaticBuildingFavorPerTurnEffect::BuildingFavorPerTurnData::BuildingFavorPerTurnData() = default;

// Linux XP2 RVA 0x20e1570
AdjustDiplomaticBuildingFavorPerTurnEffect::BuildingFavorPerTurnData::~BuildingFavorPerTurnData() = default;

} // namespace GameCore::AI
