#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitUpgradeDiscountEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce640
GameEffectAnalysis::AnalysisData* AdjustUnitUpgradeDiscountEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    DiscountData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5050, 0x33, 0) DiscountData;
    data->m_amount = float(processor.GetNumericValue("Amount", 0).AsInt()) * 0.01f;
    return data;
}

// Linux XP2 RVA 0x20ce770
bool AdjustUnitUpgradeDiscountEffect::Analyze(
    GameModifierAnalysis& analysis,
    const AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const DiscountData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;

    const auto& units = analysis.Player->GetUnits();
    for (const auto& unit : units) {
        if (!GameCore::Unit::Upgrade::Manager::Get().CanUpgrade(&unit, true, nullptr)) continue;

        int upgradeCost =
            GameCore::Unit::Upgrade::Manager::Get().GetUpgradeCost(&unit);
        GameCore::FixedPoint discount =
            GameCore::FixedPoint{upgradeCost} * data->m_amount;
        analysis.ExpectedBonusValue +=
            (ValueManager::NormalizeYields(
                 discount, GameCore::YIELD_GOLD, analysis.Player) *
             GameCore::FixedPoint{0.75f})
                .AsInt();
    }
    return true;
}

} // namespace GameCore::AI
