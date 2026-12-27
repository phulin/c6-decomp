#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitLoyaltyDamageEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustUnitLoyaltyDamageEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_CITY_BASE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cd880
GameEffectAnalysis::AnalysisData* AdjustUnitLoyaltyDamageEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    DamageData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4843, 0x33, 0) DamageData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20cd970
bool AdjustUnitLoyaltyDamageEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const DamageData*>(baseData);
    if (analysis.Unit1 == static_cast<UnitTypes>(-1) || !analysis.Player) return true;

    const int numMajorWars = analysis.Player->GetDiplomacy().NumMajorCivWars();
    if (numMajorWars <= 0) return true;

    FixedPoint warBonus{ValueManager::DiscountFixedAmount(
        ValueManager::NormalizePseudoYields(
            FixedPoint{data->m_amount} / FixedPoint{100}, GameCore::PSEUDOYIELD_CITY_BASE,
            analysis.Player, static_cast<PlayerTypes>(-1)),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt()};
    warBonus *= FixedPoint{numMajorWars * 3};
    analysis.ExpectedBonusValue += warBonus.AsInt();
    return true;
}

} // namespace GameCore::AI
