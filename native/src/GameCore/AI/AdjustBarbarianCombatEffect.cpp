#include "GameCore/AI/AdjustBarbarianCombatEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d3150
GameEffectAnalysis::AnalysisData* AdjustBarbarianCombatEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<CombatAdjustmentData>();
    data->m_multiplier = std::exp(Context::Globals::GetParameters()->COMBAT_POWER_SCALING() * float(amount));
    return data.release();
}

} // namespace GameCore::AI
