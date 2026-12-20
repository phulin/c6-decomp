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
    auto data = std::make_unique<GrantInfluenceData>();
    data->m_amount = amount;
    return data.release();
}

} // namespace GameCore::AI
