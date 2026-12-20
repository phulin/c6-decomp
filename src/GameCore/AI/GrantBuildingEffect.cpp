#include "GameCore/AI/GrantBuildingEffect.hpp"

#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4840
GameEffectAnalysis::AnalysisData* GrantBuildingEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    if (building == UINT32_MAX) return nullptr;
    auto data = std::make_unique<GrantBuildingData>();
    data->m_building = BuildingTypes(int(building));
    return data.release();
}

// Linux XP2 RVA 0x20d4910
bool GrantBuildingEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const GrantBuildingData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    const auto type = int(data->m_building);
    if (!analysis.City->GetBuildings().HasBuilding(type) &&
        analysis.City->GetBuildQueue().CanConstruct(type, -1)) {
        const auto* building = Definitions::GetBuildingDefinitions().At(unsigned(type));
        Simulation::YieldAnalysis::Accumulate(analysis, building->GetCost());
    }
    return true;
}

// Linux XP2 RVA 0x20dff80
GrantBuildingEffect::GrantBuildingData::GrantBuildingData() = default;

// Linux XP2 RVA 0x20e2080
GrantBuildingEffect::GrantBuildingData::~GrantBuildingData() = default;

} // namespace GameCore::AI
