#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustUnitChargesEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ccff0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitChargesEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    ChargeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5474, 0x33, 0) ChargeData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20cd0e0
bool AdjustUnitChargesEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    if (!analysis.Unit) return true;
    if (!analysis.Player) return true;
    if (analysis.Unit->GetBuildCharges() <= 0) return true;

    const auto* data = static_cast<const ChargeData*>(baseData);
    FixedPoint bestImprovementValue{0};
    for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
        const GameCore::AI::CityBuild& cityAi = city.GetCityBuildAI();
        const GameCore::ImprovementTypes bestImprovement = cityAi.GetBestImprovementToMake();
        const GameCore::Map::Plot::Instance* bestPlot = cityAi.GetBestLocationFor(
            bestImprovement, GameCore::ResourceTypes(-1), false);
        if (bestImprovement != GameCore::ImprovementTypes(-1) && bestPlot) {
            const FixedPoint improvementValue = cityAi.PresentValueOf(bestImprovement, bestPlot);
            bestImprovementValue = bestImprovementValue < improvementValue
                ? improvementValue : bestImprovementValue;
        }
    }

    if (bestImprovementValue > FixedPoint{0}) {
        analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
            bestImprovementValue * FixedPoint{data->m_amount},
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
