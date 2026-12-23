#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDuplicateInfluenceTokenRivalEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8a10
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustDuplicateInfluenceTokenRivalEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7878, 0x33, 0) TokenData;
    data->m_Amount = amount;
    return data;
}

} // namespace GameCore::AI
