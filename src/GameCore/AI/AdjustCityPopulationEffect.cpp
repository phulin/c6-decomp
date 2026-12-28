#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityPopulationEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityPopulationEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_FOOD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1860
GameEffectAnalysis::AnalysisData* AdjustCityPopulationEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    CityPopData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3984, 0x33, 0) CityPopData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c1950
bool AdjustCityPopulationEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityPopData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;

    int foodNeeded = 0;
    for (int extraPop = 0; extraPop < data->m_amount; ++extraPop) {
        foodNeeded += Rules::Economic::Get().GetGrowthThreshold(analysis.City->GetPopulation() + extraPop);
    }
    const auto value = ValueManager::DiscountFixedAmount(
        ValueManager::NormalizeYields(FixedPoint{foodNeeded}, GameCore::YIELD_FOOD, nullptr),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
