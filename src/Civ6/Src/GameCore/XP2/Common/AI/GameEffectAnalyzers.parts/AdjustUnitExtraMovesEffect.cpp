#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustUnitExtraMovesEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cd610
GameEffectAnalysis::AnalysisData* AdjustUnitExtraMovesEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    MoveData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4803, 0x33, 0) MoveData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20cd700
bool AdjustUnitExtraMovesEffect::Analyze(
    GameModifierAnalysis& analysis,
    const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const MoveData* const data = static_cast<const MoveData*>(baseData);
    if (!data) return false;

    if (analysis.Unit && analysis.Player) {
        FixedPoint bonus{0};
        if (analysis.Unit->GetMaxMoves() > 0) {
            const FixedPoint unitEfficiency =
                analysis.Player->GetGrandStrategicAI().GetUnitProduction().GetUnitEfficiency(
                    analysis.Unit->GetType());
            bonus = unitEfficiency * FixedPoint{data->m_amount} /
                    FixedPoint{analysis.Unit->GetMaxMoves()};
        }
        const auto value = ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizeYields(bonus, YIELD_PRODUCTION, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

} // namespace GameCore::AI
