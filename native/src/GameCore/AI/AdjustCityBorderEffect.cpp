#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityBorderEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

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
    if (!analysis.City) return true;
    const auto& city = *analysis.City;
    const auto culture = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_CULTURE"));
    if (culture == static_cast<YieldTypes>(-1)) return false;
    const auto amount = city.GetYield(culture) *
                        static_cast<const CultureYieldData*>(baseData)->m_percentIncrease;
    const auto income = ValueManager::NormalizeYields(amount, culture, analysis.Player);
    const auto stream = income * FixedPoint{0.5f};
    const auto end = ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon);
    const auto start = ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned((end - start).AsInt()));
    return true;
}

} // namespace GameCore::AI
