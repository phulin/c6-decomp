#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustGreatPersonPtsPercentEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c6460
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustGreatPersonPtsPercentEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GreatPersonData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5345, 0x33, 0) GreatPersonData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c6550
bool AdjustGreatPersonPtsPercentEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const GreatPersonData*>(baseData);
    if (!data) return false;

    const auto greatPersonClass = analysis.GreatPersonClass;
    if (analysis.Player->GetID() != analysis.Opponent) return true;

    const FixedPoint actualAmount =
        analysis.Player->GetGreatPeoplePoints().GetPointsEarnedThisTurn(greatPersonClass) *
        FixedPoint{0.01f} * FixedPoint{data->m_amount};
    const FixedPoint income = ValueManager::NormalizeYields(actualAmount, YIELD_GOLD, analysis.Player);
    const FixedPoint value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
