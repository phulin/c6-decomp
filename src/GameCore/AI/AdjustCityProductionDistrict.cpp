#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityProductionDistrict.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityProductionDistrict.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1c00
GameEffectAnalysis::AnalysisData* AdjustCityProductionDistrict::InitializeData(const GameEffects::ArgumentList& arguments) const {
    ProductionChange* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1617, 0x33, 0) ProductionChange;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c1cf0
bool AdjustCityProductionDistrict::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ProductionChange*>(baseData);
    if (!data) return false;
    if (analysis.City || analysis.DistrictInstance) {
        FixedPoint bonusProduction = data->m_amount * 0.25f;
        analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizeYields(bonusProduction, YIELD_PRODUCTION, nullptr),
            analysis.DiscountRate, analysis.StartTurn, analysis.TimeHorizon).AsInt());
    }
    return true;
}

} // namespace GameCore::AI
