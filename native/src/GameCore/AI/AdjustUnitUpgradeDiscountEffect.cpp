#include "GameCore/AI/AdjustUnitUpgradeDiscountEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce640
GameEffectAnalysis::AnalysisData* AdjustUnitUpgradeDiscountEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto data = std::make_unique<DiscountData>();
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    data->m_amount = float(amount) * 0.01f;
    return data.release();
}

} // namespace GameCore::AI
