#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustUnitUpgradeDiscountEffect.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce640
GameEffectAnalysis::AnalysisData* AdjustUnitUpgradeDiscountEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto data = std::make_unique<DiscountData>();
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    data->m_amount = float(amount) * 0.01f;
    return data.release();
}

// Linux XP2 RVA 0x20ce770
bool AdjustUnitUpgradeDiscountEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DiscountData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    for (const auto& unit : analysis.Player->GetUnits()->units.Native()) {
        const auto* components = analysis.Player->game->components;
        const auto* upgrades = components ? Unit::Upgrade::Manager::Get(*components) : nullptr;
        if (!upgrades) throw std::logic_error("upgrade discount analysis needs the active upgrade manager");
        if (!upgrades->CanUpgrade(&unit, true, nullptr)) continue;
        const auto savings = data->m_amount * FixedPoint{upgrades->GetUpgradeCost(&unit)};
        const auto gold = Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD");
        const auto value = ValueManager::NormalizeYields(savings, YieldTypes(gold), analysis.Player);
        Simulation::YieldAnalysis::Accumulate(analysis, (value * FixedPoint{0.75f}).AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20df140
AdjustUnitUpgradeDiscountEffect::DiscountData::DiscountData() = default;

// Linux XP2 RVA 0x20e1a80
AdjustUnitUpgradeDiscountEffect::DiscountData::~DiscountData() = default;

} // namespace GameCore::AI
