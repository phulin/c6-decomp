#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustCityFreePowerEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0c50
GameEffectAnalysis::AnalysisData* AdjustCityFreePowerEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &FreePowerData::m_amount);
}

// Linux XP2 RVA 0x20c0d40
bool AdjustCityFreePowerEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    if (!analysis.City) return true;
    const auto value = ValueManager::PowerValue(*analysis.Player, *analysis.City,
        static_cast<const FreePowerData*>(baseData)->m_amount, FixedPoint{analysis.DiscountRate},
        analysis.StartTurn, analysis.TimeHorizon);
    if (value.raw == Simulation::AICities::invalid_value) return false;
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20ddc80
AdjustCityFreePowerEffect::FreePowerData::FreePowerData() = default;

// Linux XP2 RVA 0x20e0f50
AdjustCityFreePowerEffect::FreePowerData::~FreePowerData() = default;

} // namespace GameCore::AI
