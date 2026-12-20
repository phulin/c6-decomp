#include "GameCore/AI/AdjustCitySpyDefenseEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Founding.hpp"
#include "Simulation/CityDefenseAnalysis.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2670
GameEffectAnalysis::AnalysisData* AdjustCitySpyDefenseEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool amount = processor.GetBooleanValue("Protected", false);
    if (!amount) return nullptr;
    auto data = std::make_unique<CitySpyData>();
    data->m_amount = FixedPoint{0.01f};
    return data.release();
}

// Linux XP2 RVA 0x20c2780
bool AdjustCitySpyDefenseEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* known = Simulation::AICities::KnownCity(analysis);
    if (!known) return true;
    if (!analysis.City->HasCityBuildAI() || (!analysis.City->yields && !analysis.City->GetCityBuildAI().yields))
        return false;
    const auto* districts = analysis.City->GetDistricts().production;
    if (!districts) return false;
    const int count = districts->GetNumDistricts(true, true, false, true, false);
    // The native 0.001f coefficient quantizes to zero in Q8.
    const auto value = Simulation::AICities::ObservedCityValue(analysis, *known) *
                       FixedPoint{count} * FixedPoint{0.001f};
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20ddef0
AdjustCitySpyDefenseEffect::CitySpyData::CitySpyData() = default;

// Linux XP2 RVA 0x20e1190
AdjustCitySpyDefenseEffect::CitySpyData::~CitySpyData() = default;

} // namespace GameCore::AI
