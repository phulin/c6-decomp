#include "GameCore/AI/GrantInfluenceWonderEffect.hpp"

#include "GameCore/AI/InfluenceAnalysis.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d49c0
GameEffectAnalysis::AnalysisData* GrantInfluenceWonderEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (amount <= 0) return nullptr;
    auto data = std::make_unique<GrantInfluenceData>();
    data->m_amount = amount;
    return data.release();
}

// Linux XP2 RVA 0x20d4ab0
bool GrantInfluenceWonderEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const GrantInfluenceData*>(baseData);
    if (!data) return false;
    const auto* influence = analysis.Player ? analysis.Player->GetInfluence() : nullptr;
    if (!influence) return false;
    const int points = int(unsigned(data->m_amount) * unsigned(influence->GetPointsThreshold()));
    Simulation::InfluenceAnalysis::AddTokens(analysis, points);
    return true;
}

// Linux XP2 RVA 0x20dffa0
GrantInfluenceWonderEffect::GrantInfluenceData::GrantInfluenceData() = default;

// Linux XP2 RVA 0x20e20a0
GrantInfluenceWonderEffect::GrantInfluenceData::~GrantInfluenceData() = default;

} // namespace GameCore::AI
