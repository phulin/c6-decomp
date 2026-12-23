#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantAllTechBoostByEra.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d2da0
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantAllTechBoostByEra::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto& eras = Definitions::GetEraDefinitions();
    const auto start = processor.GetDefinitionIndex("StartEraType", eras, UINT32_MAX);
    const auto end = processor.GetDefinitionIndex("EndEraType", eras, UINT32_MAX);
    if (start == UINT32_MAX || end == UINT32_MAX) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6191, 0x33, 0) EraData;
    data->m_startEra = EraTypes(start);
    data->m_endEra = EraTypes(end);
    return data;
}

} // namespace GameCore::AI
