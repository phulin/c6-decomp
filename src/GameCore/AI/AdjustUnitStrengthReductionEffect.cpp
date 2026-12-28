#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitStrengthReductionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustUnitStrengthReductionEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20db2a0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitStrengthReductionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    StengthData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6313, 0x33, 0) StengthData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20db390
bool AdjustUnitStrengthReductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const StengthData*>(baseData);
    if (analysis.Unit) {
        const float multiplier =
            static_cast<float>(analysis.Unit->GetCombat(false)) /
            static_cast<float>(Player::Manager::GetInstance()
                                   .GetPlayer(analysis.Unit->GetOwner())
                                   .GetStats()
                                   .GetMaxMeleeStrengthTrained()) * 0.5f;
        const FixedPoint expectedValue = ValueManager::NormalizePseudoYields(
            FixedPoint{static_cast<float>(data->m_Amount) * multiplier * 0.01f},
            GameCore::PSEUDOYIELD_UNIT_COMBAT,
            &Player::Manager::GetInstance().GetPlayer(analysis.Unit->GetOwner()),
            static_cast<PlayerTypes>(-1));
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            expectedValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
