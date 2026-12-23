#include "GameCore/AI/AddReligiousBuildingMultEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bd8c0
GameCore::AI::GameEffectAnalysis::AnalysisData * AddReligiousBuildingMultEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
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

} // namespace GameCore::AI
