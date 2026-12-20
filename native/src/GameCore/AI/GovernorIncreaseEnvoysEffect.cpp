#include "GameCore/AI/GovernorIncreaseEnvoysEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d27e0
GameEffectAnalysis::AnalysisData* GovernorIncreaseEnvoysEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<EnvoysData>();
    data->m_amount = FixedPoint{float(amount) * 0.01f};
    return data.release();
}

} // namespace GameCore::AI
