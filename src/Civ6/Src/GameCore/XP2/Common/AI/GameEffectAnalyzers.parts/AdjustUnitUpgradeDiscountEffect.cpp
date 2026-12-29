#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustUnitUpgradeDiscountEffect.cpp.h"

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
    if (analysis.Player) {
        for (const auto& unit : analysis.Player->GetUnits()) {
            if (GameCore::Unit::Upgrade::Manager::Get().CanUpgrade(&unit, true, nullptr)) {
                int upgradeCost = GameCore::Unit::Upgrade::Manager::Get().GetUpgradeCost(&unit);
                FixedPoint discount = data->m_amount * upgradeCost;
                analysis.ExpectedBonusValue +=
                    (ValueManager::NormalizeYields(discount, GameCore::YIELD_GOLD, analysis.Player) * 0.75f).AsInt();
            }
        }
    }
    return true;
}

} // namespace GameCore::AI
