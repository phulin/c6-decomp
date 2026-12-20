#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustUnitXpEffect.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ccd60
GameEffectAnalysis::AnalysisData* AdjustUnitXpEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<XpData>();
    const auto gold = Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD");
    data->m_amount = ValueManager::NormalizeYields(FixedPoint{float(amount) * 0.01f}, YieldTypes(gold), nullptr);
    return data.release();
}

// Linux XP2 RVA 0x20ccec0
bool AdjustUnitXpEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const XpData*>(baseData);
    if (!data) return false;
    if (const auto* unit = analysis.Unit) {
        const auto* roster = analysis.Player ? analysis.Player->GetUnits() : nullptr;
        if (!roster) throw std::logic_error("unit XP analysis needs the active roster");
        if (!Simulation::Fortify::IsCombat(roster->movement.units.at(unit->GetID()))) return true;
        if (!roster->grants) throw std::logic_error("unit XP analysis needs bound experience");
        const auto& xp = roster->grants->GetExperience(const_cast<Unit::Instance&>(*unit));
        const auto income = data->m_amount * FixedPoint{xp.GetLevel()};
        const auto value = ValueManager::DiscountIncomeStream(income, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon);
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    } else if (const auto* city = analysis.City) {
        const auto* rates = city->yields ? &*city->yields : city->m_pCityBuildAI ? city->m_pCityBuildAI->yields : nullptr;
        if (!rates) throw std::logic_error("city XP analysis needs current yields");
        const auto production = Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION");
        const auto income = data->m_amount * FixedPoint::FromRaw(rates->GetYield(production));
        const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                                   analysis.StartTurn, analysis.TimeHorizon);
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20dee60
AdjustUnitXpEffect::XpData::XpData() = default;

// Linux XP2 RVA 0x20e1950
AdjustUnitXpEffect::XpData::~XpData() = default;

} // namespace GameCore::AI
