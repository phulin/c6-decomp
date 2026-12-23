#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantInfluenceWonderEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d49c0
GameEffectAnalysis::AnalysisData* GrantInfluenceWonderEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount <= 0) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6729, 0x33, 0) GrantInfluenceData;
    data->m_amount = amount;
    return data;
}

} // namespace GameCore::AI
