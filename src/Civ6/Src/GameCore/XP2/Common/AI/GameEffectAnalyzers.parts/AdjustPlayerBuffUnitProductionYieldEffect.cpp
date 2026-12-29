#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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
