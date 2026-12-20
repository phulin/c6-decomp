#include "GameCore/AI/PlayerTourismEffect.hpp"

#include "GameCore/City/Culture.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20caf70
GameEffectAnalysis::AnalysisData* PlayerTourismEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<TourismData>();
    data->m_amount = float(amount) * 0.01f;
    return data.release();
}

// Linux XP2 RVA 0x20cb0b0
bool PlayerTourismEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TourismData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto* cities = analysis.Player->GetCities();
    if (!cities) return false;
    unsigned total = 0;
    for (const auto& [id, city] : cities->GetList()) {
        const auto* source = city.yields ? city.yields->great_work_source : nullptr;
        if (!source) return false;
        total += unsigned(source->GetTourism());
    }
    const auto amount = data->m_amount * FixedPoint{int(total)};
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_TOURISM")};
    const auto income = ValueManager::NormalizePseudoYields(amount, yield, analysis.Player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dec60
PlayerTourismEffect::TourismData::TourismData() = default;

// Linux XP2 RVA 0x20e1810
PlayerTourismEffect::TourismData::~TourismData() = default;

} // namespace GameCore::AI
