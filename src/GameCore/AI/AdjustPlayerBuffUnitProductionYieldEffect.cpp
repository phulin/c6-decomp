#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPlayerBuffUnitProductionYieldEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPlayerBuffUnitProductionYieldEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d38f0
GameEffectAnalysis::AnalysisData* AdjustPlayerBuffUnitProductionYieldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    ProductionYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1395, 0x33, 0) ProductionYieldData;
        data->yieldType = YieldTypes(processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX));
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d3a20
bool AdjustPlayerBuffUnitProductionYieldEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ProductionYieldData*>(baseData);
    if (!data) return false;

    auto yieldType = data->yieldType;
    if (yieldType == static_cast<YieldTypes>(-1)) {
        yieldType = analysis.Yield;
        if (yieldType == static_cast<YieldTypes>(-1)) return false;
    }

    if (data->m_amount > 0 && analysis.Player &&
        analysis.Player->GetID() == analysis.Opponent) {
        const FixedPoint perTurnValue = ValueManager::NormalizeYields(
            analysis.Player->GetStats().GetYield(yieldType, true).ScaleByPercentage(
                FixedPoint{data->m_amount}, nullptr),
            yieldType, analysis.Player) * FixedPoint{0.5f};
        const auto value = ValueManager::DiscountTimedIncomeStream(
            perTurnValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += value.AsInt();
        return true;
    }

    if (data->m_amount < 0) {
        if (analysis.Player && analysis.Player->GetID() == analysis.Opponent) return true;

        FixedPoint perTurnValue = ValueManager::NormalizeYields(
            GameCore::Player::Manager::GetInstance().GetPlayer(analysis.Opponent)
                .GetStats().GetYield(yieldType, true).ScaleByPercentage(
                    FixedPoint{data->m_amount}, nullptr),
            yieldType, analysis.Player);

        if (analysis.Player && analysis.Player->GetDiplomacy().IsAtWarWith(analysis.Opponent)) {
            if (analysis.Player &&
                analysis.Player->GetStats().GetMilitaryStrength(
                    static_cast<GameCore::DomainTypes>(-1), yieldType != static_cast<YieldTypes>(2)) >
                    GameCore::Player::Manager::GetInstance().GetPlayer(analysis.Opponent)
                        .GetStats().GetMilitaryStrength(
                            static_cast<GameCore::DomainTypes>(-1), yieldType != static_cast<YieldTypes>(2))) {
                perTurnValue *= FixedPoint{2};
            } else {
                perTurnValue *= FixedPoint{0.25f};
            }
        } else {
            perTurnValue *= FixedPoint{0.33f};
        }

        const auto value = ValueManager::DiscountTimedIncomeStream(
            perTurnValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue = std::max(analysis.ExpectedBonusValue, value.AsInt());
        return true;
    }
    return true;
}

} // namespace GameCore::AI
