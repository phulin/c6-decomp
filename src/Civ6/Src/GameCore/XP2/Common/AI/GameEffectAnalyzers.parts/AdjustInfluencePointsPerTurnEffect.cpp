#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustInfluencePointsPerTurnEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9af0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustInfluencePointsPerTurnEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    InfluenceData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3850, 0x33, 0) InfluenceData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c9be0
bool AdjustInfluencePointsPerTurnEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const InfluenceData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;

    const auto income = ValueManager::NormalizePseudoYields(
        GameCore::FixedPoint{data->m_amount}, GameCore::PSEUDOYIELD_INFLUENCE,
        analysis.Player, static_cast<GameCore::PlayerTypes>(-1));
    const auto value =
        ValueManager::DiscountIncomeStream(
            income, GameCore::FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
        ValueManager::DiscountIncomeStream(
            income, GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
