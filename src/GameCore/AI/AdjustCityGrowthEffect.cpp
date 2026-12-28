#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityGrowthEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityGrowthEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_FOOD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c10a0
GameEffectAnalysis::AnalysisData* AdjustCityGrowthEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    CityGrowthData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1399, 0x33, 0) CityGrowthData;
        data->m_multiplier = float(amount) * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20c11e0
bool AdjustCityGrowthEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityGrowthData*>(baseData);
    if (!data) return false;

    const int STANDARD_SURPLUS_FOOD = 2;
    if (analysis.City) {
        analysis.Yield = static_cast<YieldTypes>(-1);
        analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizeYields(
                analysis.City->GetGrowth().GetFoodSurplus() * data->m_multiplier,
                GameCore::YIELD_FOOD, nullptr),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon).AsInt();
    } else {
        analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizeYields(
                data->m_multiplier * FixedPoint{STANDARD_SURPLUS_FOOD},
                GameCore::YIELD_FOOD, nullptr),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
