#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustGreatPersonPtsEffect.hpp"

#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c6260
GameEffectAnalysis::AnalysisData* AdjustGreatPersonPtsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto type = processor.GetDefinitionIndex(
        "GreatPersonClassType", Definitions::GetGreatPersonClassDefinitions(), UINT32_MAX);
    if (!amount || type == UINT32_MAX) return nullptr;
    auto data = std::make_unique<GreatPersonData>();
    data->m_amount = amount;
    data->m_greatPerson = GreatPersonClassTypes(int(type));
    return data.release();
}

// Linux XP2 RVA 0x20c6390
bool AdjustGreatPersonPtsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto& data = *static_cast<const GreatPersonData*>(baseData);
    const auto* row = Definitions::GetGreatPersonClassDefinitions().Find(unsigned(data.m_greatPerson));
    if (!row || !row->GetPseudoYieldReference()) return false;
    const auto yield = PseudoYieldTypes(int(row->GetPseudoYieldReference()->GetCollectionIndex()));
    const auto income = ValueManager::NormalizePseudoYields(FixedPoint{data.m_amount}, yield, analysis.Player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountIncomeStream(income, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20de6b0
AdjustGreatPersonPtsEffect::GreatPersonData::GreatPersonData() = default;

// Linux XP2 RVA 0x20e14b0
AdjustGreatPersonPtsEffect::GreatPersonData::~GreatPersonData() = default;

} // namespace GameCore::AI
