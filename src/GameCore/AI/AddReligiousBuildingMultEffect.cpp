#include "GameCore/AI/AddReligiousBuildingMultEffect.hpp"

#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bd8c0
GameEffectAnalysis::AnalysisData* AddReligiousBuildingMultEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (type == UINT32_MAX) return nullptr;
    auto data = std::make_unique<BuildingData>();
    data->m_yield = YieldTypes(int(type));
    return data.release();
}

// Linux XP2 RVA 0x20bd990
bool AddReligiousBuildingMultEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData && analysis.Player;
}

// Linux XP2 RVA 0x20dd630
AddReligiousBuildingMultEffect::BuildingData::BuildingData() = default;

// Linux XP2 RVA 0x20e0cf0
AddReligiousBuildingMultEffect::BuildingData::~BuildingData() = default;

} // namespace GameCore::AI
