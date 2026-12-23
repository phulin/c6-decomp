#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustProjectProductionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Project.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cb460
GameEffectAnalysis::AnalysisData* AdjustProjectProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    ProjectProductionData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto project = processor.GetDefinitionIndex("ProjectType", Definitions::GetProjectDefinitions(), UINT32_MAX);
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4239, 0x33, 0) ProjectProductionData;
    data->m_amount = float(amount) * 0.01f;
    data->m_project = ProjectTypes(project);
    return data;
}

} // namespace GameCore::AI
