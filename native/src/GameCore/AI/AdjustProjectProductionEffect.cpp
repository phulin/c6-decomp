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
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto project = processor.GetDefinitionIndex("ProjectType", Definitions::GetProjectDefinitions(), UINT32_MAX);
    if (!amount) return nullptr;
    auto data = std::make_unique<ProjectProductionData>();
    data->m_amount = float(amount) * 0.01f;
    data->m_project = ProjectTypes(project);
    return data.release();
}

} // namespace GameCore::AI
