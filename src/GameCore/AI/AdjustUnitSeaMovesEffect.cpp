#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustUnitSeaMovesEffect.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Player/Instance.hpp"

#include "Simulation/UnitModifierValue.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d0020
GameEffectAnalysis::AnalysisData* AdjustUnitSeaMovesEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<MoveData>();
    data->m_amount = amount;
    return data.release();
}

// Linux XP2 RVA 0x20d0110
bool AdjustUnitSeaMovesEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const MoveData*>(baseData);
    if (!data) return false;
    if (!analysis.Unit || !analysis.Player) return true;
    const auto& moving = analysis.Player->GetUnits()->movement.units.at(analysis.Unit->GetID());
    if (moving.GetDomain() != 0) return true;
    float amount = 0.0f;
    if (moving.GetMaxMoves() > 0) {
        const float halfCost = float(Simulation::UnitModifierValue::Cost(analysis)) * 0.5f;
        amount = float(data->m_amount) * halfCost / float(moving.GetMaxMoves());
    }
    const auto production = Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION");
    const auto bonus = ValueManager::NormalizeYields(FixedPoint{amount}, YieldTypes(production), analysis.Player);
    const auto value = ValueManager::DiscountFixedAmount(bonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20df3c0
AdjustUnitSeaMovesEffect::MoveData::MoveData() = default;

// Linux XP2 RVA 0x20e1bc0
AdjustUnitSeaMovesEffect::MoveData::~MoveData() = default;

} // namespace GameCore::AI
