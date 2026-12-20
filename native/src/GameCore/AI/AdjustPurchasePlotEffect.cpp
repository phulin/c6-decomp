#include "GameCore/AI/AdjustPurchasePlotEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6a60
GameEffectAnalysis::AnalysisData* AdjustPurchasePlotEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<PurchasePlotData>();
    data->m_multiplier = amount;
    return data.release();
}

} // namespace GameCore::AI
