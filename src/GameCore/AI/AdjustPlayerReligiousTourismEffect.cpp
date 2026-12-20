#include "Simulation/FoundCity/Player.hpp"
#include "GameCore/AI/AdjustPlayerReligiousTourismEffect.hpp"

#include "GameCore/City/Culture.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9ed0
GameEffectAnalysis::AnalysisData* AdjustPlayerReligiousTourismEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    if (!processor.GetBooleanValue("Enable", false)) return nullptr;
    auto data = std::make_unique<TourismData>();
    data->m_enable = true;
    return data.release();
}

// Linux XP2 RVA 0x20c9fa0
bool AdjustPlayerReligiousTourismEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;
    const auto* cities = analysis.Player->GetCities();
    if (!cities) return false;
    unsigned total = 0;
    for (const auto& [slot, city] : cities->GetList()) {
        const auto* source = city.yields ? city.yields->great_work_source : nullptr;
        if (!source) return false;
        total += unsigned(source->GetReligiousTourism());
    }
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_TOURISM")};
    const auto income = ValueManager::NormalizePseudoYields(
        FixedPoint{float(int(total)) * 0.5f}, yield, analysis.Player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20deb20
AdjustPlayerReligiousTourismEffect::TourismData::TourismData() = default;

// Linux XP2 RVA 0x20e16f0
AdjustPlayerReligiousTourismEffect::TourismData::~TourismData() = default;

} // namespace GameCore::AI
