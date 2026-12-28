#include "Platform/Memory.hpp"
#include "GameCore/AI/AddReligiousBuildingMultEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AddReligiousBuildingMultEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bd8c0
GameCore::AI::GameEffectAnalysis::AnalysisData * AddReligiousBuildingMultEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    BuildingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (type != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8455, 0x33, 0) BuildingData;
        data->m_yield = YieldTypes(int(type));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20bd990
bool AddReligiousBuildingMultEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData && analysis.Player;
}

} // namespace GameCore::AI
