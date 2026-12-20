#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustSpyBonusEffect.hpp"

#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8f90
GameEffectAnalysis::AnalysisData* AdjustSpyBonusEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool offense = processor.GetBooleanValue("Offense", true);
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<SpyBonusData>();
    data->m_Offense = offense;
    data->m_Amount = amount;
    return data.release();
}

// Linux XP2 RVA 0x20d90c0
bool AdjustSpyBonusEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const SpyBonusData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto& player = *analysis.Player;
    const auto spy = Definitions::GetUnitDefinitions().FindIndex("UNIT_SPY");
    if (spy == -1 || !player.GetUnits()) return false;
    const int count = player.GetUnits()->GetNumUnitsOfType(spy);
    const auto amount = FixedPoint{float(int(unsigned(count) * unsigned(data->m_Amount))) * 0.05f};
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_UNIT_SPY")};
    auto income = ValueManager::NormalizePseudoYields(amount, yield, &player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountFixedAmount(income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e06d0
AdjustSpyBonusEffect::SpyBonusData::SpyBonusData() = default;

// Linux XP2 RVA 0x20e28d0
AdjustSpyBonusEffect::SpyBonusData::~SpyBonusData() = default;

} // namespace GameCore::AI
