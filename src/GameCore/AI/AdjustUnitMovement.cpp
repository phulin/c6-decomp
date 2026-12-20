#include "GameCore/AI/AdjustUnitMovement.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "Simulation/UnitModifierValue.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce3b0
GameEffectAnalysis::AnalysisData* AdjustUnitMovement::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto data = std::make_unique<MoveData>();
    data->m_amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    return data.release();
}

// Linux XP2 RVA 0x20ce490
bool AdjustUnitMovement::Analyze(GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    const auto* unit = analysis.Unit;
    const auto* data = static_cast<const MoveData*>(baseData);
    const auto normalize = [](FixedPoint amount) {
        const auto type = Definitions::GetPseudoYieldDefinitions().FindIndex("PSEUDOYIELD_UNIT_COMBAT");
        return ValueManager::NormalizePseudoYields(amount, PseudoYieldTypes(type), nullptr, PlayerTypes{-1});
    };
    if (unit && !unit->operations.IsDelayedDeath() &&
        unit->IsCombat() &&
        unit->GetPlot(Context::Globals::GetMap()->grid)) {
        const auto cost = Simulation::UnitModifierValue::Cost(analysis);
        const auto value = normalize(FixedPoint{float(cost) * (float(data->m_amount) * 0.33f)});
        analysis.ExpectedBonusValue = std::max(analysis.ExpectedBonusValue, value.AsInt());
    } else if (const auto* city = analysis.City) {
        const auto* rates = city->yields ? &*city->yields : city->m_pCityBuildAI ? city->m_pCityBuildAI->yields : nullptr;
        if (!rates) throw std::logic_error("city movement analysis needs current yields");
        const auto production = Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION");
        auto amount = FixedPoint::FromRaw(rates->GetYield(production));
        amount *= FixedPoint{data->m_amount};
        const auto bonus = ValueManager::DiscountTimedIncomeStream(normalize(amount), FixedPoint{analysis.DiscountRate},
                                                                   analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(bonus.AsInt()));
    }
    return true;
}

// Linux XP2 RVA 0x20df120
AdjustUnitMovement::MoveData::MoveData() = default;

// Linux XP2 RVA 0x20e1a60
AdjustUnitMovement::MoveData::~MoveData() = default;

} // namespace GameCore::AI
