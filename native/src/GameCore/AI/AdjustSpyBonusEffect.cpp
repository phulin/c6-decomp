#include "GameCore/AI/AdjustSpyBonusEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8f90
GameEffectAnalysis::AnalysisData* AdjustSpyBonusEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool offense = processor.GetBooleanValue("Offense", true);
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<SpyBonusData>();
    data->m_Offense = offense;
    data->m_Amount = amount;
    return data.release();
}

} // namespace GameCore::AI
