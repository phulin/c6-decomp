#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitSeaMovesEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d0020
GameEffectAnalysis::AnalysisData* AdjustUnitSeaMovesEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5474, 0x33, 0) MoveData;
    data->m_amount = amount;
    return data;
}

} // namespace GameCore::AI
