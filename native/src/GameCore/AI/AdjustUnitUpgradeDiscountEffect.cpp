#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitUpgradeDiscountEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce640
GameEffectAnalysis::AnalysisData* AdjustUnitUpgradeDiscountEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    DiscountData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5050, 0x33, 0) DiscountData;
    data->m_amount = float(processor.GetNumericValue("Amount", 0).AsInt()) * 0.01f;
    return data;
}

} // namespace GameCore::AI
