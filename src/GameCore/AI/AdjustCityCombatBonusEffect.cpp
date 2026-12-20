#include "GameCore/AI/AdjustCityCombatBonusEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Founding.hpp"
#include "Simulation/CityDefenseAnalysis.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bff30
GameEffectAnalysis::AnalysisData* AdjustCityCombatBonusEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &CityCombatData::m_amount);
}

// Linux XP2 RVA 0x20c0020
bool AdjustCityCombatBonusEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    const auto* known = Simulation::AICities::KnownCity(analysis);
    if (!known) return true;
    if (!analysis.City->HasCityBuildAI() || (!analysis.City->yields && !analysis.City->GetCityBuildAI().yields))
        return false;
    auto value = Simulation::AICities::ObservedCityValue(analysis, *known) * FixedPoint{0.01f};
    value *= FixedPoint{static_cast<const CityCombatData*>(baseData)->m_amount / 10};
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20ddba0
AdjustCityCombatBonusEffect::CityCombatData::CityCombatData() = default;

// Linux XP2 RVA 0x20e0e90
AdjustCityCombatBonusEffect::CityCombatData::~CityCombatData() = default;

} // namespace GameCore::AI
