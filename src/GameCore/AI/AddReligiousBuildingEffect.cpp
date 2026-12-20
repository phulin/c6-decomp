#include "Simulation/FoundCity/Player.hpp"
#include "GameCore/AI/AddReligiousBuildingEffect.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bd670
GameEffectAnalysis::AnalysisData* AddReligiousBuildingEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex(
        "BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    if (type == UINT32_MAX) return nullptr;
    auto data = std::make_unique<BuildingData>();
    data->m_religiousBuilding = BuildingTypes(int(type));
    return data.release();
}

// Linux XP2 RVA 0x20bd740
bool AddReligiousBuildingEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const {
    if (!baseData || !analysis.Player) return false;
    const auto type = static_cast<const BuildingData*>(baseData)->m_religiousBuilding;
    if (type == BuildingTypes{-1}) return true;
    FixedPoint best{0};
    const auto plot = PlotCoord::Default();
    const auto* cities = analysis.Player->GetCities();
    if (!cities) return false;
    for (const auto& [slot, city] : cities->GetList()) {
        const auto value = ValueManager::Value(type, FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
                                               analysis.TimeHorizon, *analysis.Player, city, plot, changes);
        if (best < value) best = value;
    }
    Simulation::YieldAnalysis::Accumulate(analysis, best.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dd520
AddReligiousBuildingEffect::BuildingData::BuildingData() = default;

// Linux XP2 RVA 0x20e0cd0
AddReligiousBuildingEffect::BuildingData::~BuildingData() = default;

} // namespace GameCore::AI
