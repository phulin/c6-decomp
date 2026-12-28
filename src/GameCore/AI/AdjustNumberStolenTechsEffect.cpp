#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustNumberStolenTechsEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustNumberStolenTechsEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_SPY;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d91d0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustNumberStolenTechsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    SpyBonusData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8031, 0x33, 0) SpyBonusData;
        data->m_Amount = amount;
    }
    return data;
}


// Linux XP2 RVA 0x20d92c0
bool AdjustNumberStolenTechsEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const SpyBonusData*>(baseData);
    if (!analysis.Player) return true;

    for (auto unit = analysis.Player->GetUnits().Begin();
         unit != analysis.Player->GetUnits().End(); unit++) {
        const auto& kUnit = *unit;
        const auto& operationQueue = kUnit.GetOperationQueue();
        for (auto Oper = operationQueue.Begin(); Oper != operationQueue.End(); ++Oper) {
            if (GameCore::Types::GetHash(Oper->eOperation) != 0xd8687469) continue;

            analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
                ValueManager::NormalizePseudoYields(
                    GameCore::FixedPoint{data->m_Amount}, GameCore::PSEUDOYIELD_UNIT_SPY,
                    analysis.Player, static_cast<GameCore::PlayerTypes>(-1)),
                GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
        }
    }
    return true;
}

} // namespace GameCore::AI
