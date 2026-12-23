#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantFaithFromHarvest.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d56a0
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantFaithFromHarvest::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6990, 0x33, 0) FaithData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20d5790
bool GrantFaithFromHarvest::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const FaithData*>(baseData);
    const auto faith = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_FAITH"));
    const auto amount = ValueManager::NormalizeYields(FixedPoint{data->m_amount}, faith, analysis.Player);
    const auto value = ValueManager::DiscountFixedAmount(amount, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

} // namespace GameCore::AI
