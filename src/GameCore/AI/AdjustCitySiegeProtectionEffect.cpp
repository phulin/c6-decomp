#include "GameCore/AI/AdjustCitySiegeProtectionEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/CityDefenseAnalysis.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2490
GameEffectAnalysis::AnalysisData* AdjustCitySiegeProtectionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool amount = processor.GetBooleanValue("Protected", false);
    if (!amount) return nullptr;
    auto data = std::make_unique<CitySiegeData>();
    data->m_protect = amount;
    return data.release();
}

// Linux XP2 RVA 0x20c2560
bool AdjustCitySiegeProtectionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* known = Simulation::AICities::KnownCity(analysis);
    if (!known) return true;
    if (!analysis.City->HasCityBuildAI() || (!analysis.City->yields && !analysis.City->GetCityBuildAI().yields))
        return false;
    const bool threat = analysis.City->GetCityBuildAI().IsUnderThreat();
    const auto value = Simulation::AICities::ObservedCityValue(analysis, *known) *
                       FixedPoint{threat ? 0.2f : 0.01f};
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dded0
AdjustCitySiegeProtectionEffect::CitySiegeData::CitySiegeData() = default;

// Linux XP2 RVA 0x20e1170
AdjustCitySiegeProtectionEffect::CitySiegeData::~CitySiegeData() = default;

} // namespace GameCore::AI
