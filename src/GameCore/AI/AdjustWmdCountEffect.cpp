#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustWmdCountEffect.hpp"

#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d0450
GameEffectAnalysis::AnalysisData* AdjustWmdCountEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto type = processor.GetDefinitionIndex("Type", Definitions::GetWMDDefinitions(), UINT32_MAX);
    if (!amount || type == UINT32_MAX) return nullptr;
    auto data = std::make_unique<WmdData>();
    data->m_amount = amount;
    data->m_bombType = WMDTypes(type);
    return data.release();
}

// Linux XP2 RVA 0x20d0580
bool AdjustWmdCountEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const WmdData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto& player = *analysis.Player;
    if (!player.m_pkWMDs) return false;
    if (player.GetWMDs().GetAllWMDCounts() > 2) return true;
    const auto radius = Definitions::GetWMDDefinitions().At(unsigned(data->m_bombType))->GetBlastRadius();
    const auto amount = FixedPoint{int(unsigned(radius) * unsigned(radius))};
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_NUCLEAR_WEAPON")};
    auto income = ValueManager::NormalizePseudoYields(amount, yield, &player, PlayerTypes{-1});
    const unsigned next = unsigned(player.GetWMDs().GetAllWMDCounts()) + 1;
    income /= FixedPoint{int(next * next)};
    income *= FixedPoint{data->m_amount};
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20df500
AdjustWmdCountEffect::WmdData::WmdData() = default;

// Linux XP2 RVA 0x20e1c10
AdjustWmdCountEffect::WmdData::~WmdData() = default;

} // namespace GameCore::AI
