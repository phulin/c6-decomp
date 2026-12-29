#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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
