#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityBorderEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_CULTURE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0410
GameEffectAnalysis::AnalysisData* AdjustCityBorderEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    CultureYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        1192, 0x33, 0) CultureYieldData;
    data->m_percentIncrease = float(amount) * 0.01f;
    return data;
}

// Linux XP2 RVA 0x20c0550
bool AdjustCityBorderEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    if (analysis.City) {
        const auto& city = *analysis.City;
        const auto* data = static_cast<const CultureYieldData*>(baseData);
        auto stream = ValueManager::NormalizeYields(
            data->m_percentIncrease * city.GetYield(YIELD_CULTURE), YIELD_CULTURE, analysis.Player);
        stream *= FixedPoint{0.5f};
        const auto value =
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
        return true;
    }
    return true;
}

} // namespace GameCore::AI
