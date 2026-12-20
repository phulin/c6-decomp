#include "GameCore/AI/AdjustPillageImprovementModEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20dacf0
GameEffectAnalysis::AnalysisData* AdjustPillageImprovementModEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<PillageModData>();
    data->m_Amount = amount;
    return data.release();
}

} // namespace GameCore::AI
