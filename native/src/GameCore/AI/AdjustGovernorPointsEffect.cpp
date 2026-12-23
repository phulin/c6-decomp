#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustGovernorPointsEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c8130
GameEffectAnalysis::AnalysisData* AdjustGovernorPointsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int delta = processor.GetNumericValue("Delta", 0).AsInt();
    if (!delta) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3450, 0x33, 0) GovernorData;
    data->m_amount = delta;
    return data;
}

} // namespace GameCore::AI
