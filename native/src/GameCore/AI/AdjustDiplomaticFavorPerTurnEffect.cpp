#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDiplomaticFavorPerTurnEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c7670
GameEffectAnalysis::AnalysisData* AdjustDiplomaticFavorPerTurnEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3272, 0x33, 0) FavorPerTurnData;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data;
}

} // namespace GameCore::AI
