#include "GameCore/AI/AdjustUnitNoForeignSpreadEffect.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20da5d0
GameEffectAnalysis::AnalysisData* AdjustUnitNoForeignSpreadEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    if (!processor.GetBooleanValue("NoSpread", false)) return nullptr;
    auto data = std::make_unique<ForeignSpreadData>();
    data->m_noSpread = true;
    return data.release();
}

// Linux XP2 RVA 0x20da6a0
bool AdjustUnitNoForeignSpreadEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;
    const auto* cities = analysis.Player->GetCities();
    if (!cities) return false;
    const int count = cities->Size();
    const auto* units = analysis.Player->GetUnits();
    if (!units || !count) return false;
    int blocked = 0;
    for (const auto& unit : units->units.Native())
        blocked += unit.GetReligion().IsNoForeignSpread();
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_UNIT_RELIGIOUS")};
    const auto unitValue = ValueManager::NormalizePseudoYields(FixedPoint{3}, yield, analysis.Player, PlayerTypes{-1});
    const auto income = unitValue * FixedPoint{blocked} / FixedPoint{count};
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, int(0u - unsigned(value.AsInt())));
    return true;
}

// Linux XP2 RVA 0x20e08e0
AdjustUnitNoForeignSpreadEffect::ForeignSpreadData::ForeignSpreadData() = default;

// Linux XP2 RVA 0x20e29f0
AdjustUnitNoForeignSpreadEffect::ForeignSpreadData::~ForeignSpreadData() = default;

} // namespace GameCore::AI
