#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDistrictGreatPersonEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GreatPersonClass.inl"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c51a0
GameEffectAnalysis::AnalysisData* AdjustDistrictGreatPersonEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto type = processor.GetDefinitionIndex("GreatPersonClassType",
                                                   Definitions::GetGreatPersonClassDefinitions(), UINT32_MAX);
    if (!amount || type == UINT32_MAX) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2656, 0x33, 0) DistrictGppData;
    data->m_amount = amount;
    data->m_gppType = GreatPersonClassTypes(int(type));
    const auto* row = Definitions::GetGreatPersonClassDefinitions().At(type);
    const auto* yield = row->GetPseudoYieldReference();
    data->m_gppYieldType = PseudoYieldTypes(int(yield->GetCollectionIndex()));
    return data;
}

// Linux XP2 RVA 0x20c52f0
bool AdjustDistrictGreatPersonEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictGppData*>(baseData);
    if (!data) return false;
    if (data->m_gppType == static_cast<GreatPersonClassTypes>(-1)) return true;
    const auto income = ValueManager::NormalizePseudoYields(FixedPoint{data->m_amount}, data->m_gppYieldType,
                                                            analysis.Player, static_cast<PlayerTypes>(-1));
    const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                              analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

// Linux XP2 RVA 0x20c53a0
bool AdjustDistrictGreatPersonEffect::AnalyzeDefault(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData) const {
    const auto* data = static_cast<const DistrictGppData*>(baseData);
    if (!data) return false;
    const auto income = ValueManager::NormalizePseudoYields(FixedPoint{float(data->m_amount) * 0.5f},
        data->m_gppYieldType, analysis.Player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                              analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

} // namespace GameCore::AI
