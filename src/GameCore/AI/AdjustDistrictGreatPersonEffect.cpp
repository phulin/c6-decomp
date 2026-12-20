#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustDistrictGreatPersonEffect.hpp"

#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c51a0
GameEffectAnalysis::AnalysisData* AdjustDistrictGreatPersonEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto type = processor.GetDefinitionIndex("GreatPersonClassType",
                                                   Definitions::GetGreatPersonClassDefinitions(), UINT32_MAX);
    if (!amount || type == UINT32_MAX) return nullptr;
    auto data = std::make_unique<DistrictGppData>();
    data->m_amount = amount;
    data->m_gppType = GreatPersonClassTypes(int(type));
    const auto* row = Definitions::GetGreatPersonClassDefinitions().At(type);
    const auto* yield = row->GetPseudoYieldReference();
    if (!yield) return nullptr;
    data->m_gppYieldType = PseudoYieldTypes(int(yield->GetCollectionIndex()));
    return data.release();
}

// Linux XP2 RVA 0x20c52f0
bool AdjustDistrictGreatPersonEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictGppData*>(baseData);
    if (!data) return false;
    if (data->m_gppType == GreatPersonClassTypes{-1}) return true;
    const auto income = ValueManager::NormalizePseudoYields(FixedPoint{data->m_amount}, data->m_gppYieldType,
                                                            analysis.Player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                              analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20c53a0
bool AdjustDistrictGreatPersonEffect::AnalyzeDefault(GameModifierAnalysis& analysis, const AnalysisData* baseData) const {
    const auto* data = static_cast<const DistrictGppData*>(baseData);
    if (!data) return false;
    const auto income = ValueManager::NormalizePseudoYields(FixedPoint{float(data->m_amount) * 0.5f},
        data->m_gppYieldType, analysis.Player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                              analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20de590
AdjustDistrictGreatPersonEffect::DistrictGppData::DistrictGppData() = default;

// Linux XP2 RVA 0x20e13b0
AdjustDistrictGreatPersonEffect::DistrictGppData::~DistrictGppData() = default;

} // namespace GameCore::AI
