#include "GameCore/AI/AdjustGreatPersonBonusEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c86e0
GameEffectAnalysis::AnalysisData* AdjustGreatPersonBonusEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto bonus = processor.GetStringValue("BonusType", nullptr);
    if (!amount || bonus.empty()) return nullptr;
    auto data = std::make_unique<GpBonusData>();
    data->m_percentageBonus = float(amount) * 0.01f;
    data->m_bonusType = GovernmentBonusTypes(Utilities::MakeHash(bonus.c_str()));
    return data.release();
}

} // namespace GameCore::AI
