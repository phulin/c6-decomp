#include "Simulation/FoundCity/Player.hpp"
#include "GameCore/AI/AdjustPlayerValidBuildingEffect.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4420
GameEffectAnalysis::AnalysisData* AdjustPlayerValidBuildingEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    if (building == UINT32_MAX) return nullptr;
    auto data = std::make_unique<ValidBuildingData>();
    data->m_building = BuildingTypes(int(building));
    return data.release();
}

// Linux XP2 RVA 0x20d44f0
bool AdjustPlayerValidBuildingEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const {
    const auto* data = static_cast<const ValidBuildingData*>(baseData);
    if (!data) return false;
    FixedPoint best{0};
    if (analysis.Player) {
        for (const auto& [id, city] : analysis.Player->GetCities()->GetList()) {
            const auto value = ValueManager::Value(data->m_building, FixedPoint{analysis.DiscountRate},
                analysis.StartTurn, analysis.TimeHorizon, *analysis.Player, city, city.GetLocation(), changes);
            if (value > best) best = value;
        }
    }
    Simulation::YieldAnalysis::Accumulate(analysis, int(float(best.AsInt()) * 1.5f));
    return true;
}

// Linux XP2 RVA 0x20dff40
AdjustPlayerValidBuildingEffect::ValidBuildingData::ValidBuildingData() = default;

// Linux XP2 RVA 0x20e2040
AdjustPlayerValidBuildingEffect::ValidBuildingData::~ValidBuildingData() = default;

} // namespace GameCore::AI
