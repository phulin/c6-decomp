#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustParadropEffect.hpp"

#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "Simulation/UnitModifierValue.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cec00
GameEffectAnalysis::AnalysisData* AdjustParadropEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto data = std::make_unique<ParadropData>();
    data->m_paradrop = processor.GetBooleanValue("CanDrop", false);
    return data.release();
}

// Linux XP2 RVA 0x20cecc0
bool AdjustParadropEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ParadropData*>(baseData);
    if (!data) return false;
    if (analysis.Unit1 == UnitTypes{-1} || !analysis.Player || !data->m_paradrop || !analysis.Unit) return true;
    const auto* row = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
    const float multiplier = float(int(9u - unsigned(row->m_BaseMoves))) * 0.33f;
    const auto amount = FixedPoint{float(Simulation::UnitModifierValue::Cost(analysis)) * multiplier};
    const auto combat = Definitions::GetPseudoYieldDefinitions().FindIndex("PSEUDOYIELD_UNIT_COMBAT");
    const auto value = ValueManager::NormalizePseudoYields(amount, PseudoYieldTypes(combat), nullptr, PlayerTypes{-1});
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20df1b0
AdjustParadropEffect::ParadropData::ParadropData() = default;

// Linux XP2 RVA 0x20e1ac0
AdjustParadropEffect::ParadropData::~ParadropData() = default;

} // namespace GameCore::AI
