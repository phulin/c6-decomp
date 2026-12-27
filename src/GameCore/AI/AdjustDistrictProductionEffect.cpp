#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDistrictProductionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDistrictProductionEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d85d0
GameEffectAnalysis::AnalysisData* AdjustDistrictProductionEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    DistrictProductionData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    if (!amount || district == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7801, 0x33, 0) DistrictProductionData;
    data->ProductionModifier = amount;
    data->DistrictType = DistrictTypes(int(district));
    return data;
}

// Linux XP2 RVA 0x20d8700
bool AdjustDistrictProductionEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData,
                                             AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const DistrictProductionData*>(baseData);
    if (!analysis.City) return true;
    if (data->DistrictType == DistrictTypes::NO_DISTRICT) return true;
    const auto* district = analysis.City->GetDistricts().GetDistrict(data->DistrictType, true);
    if (!district) return true;
    const int current = district->GetYield(YIELD_PRODUCTION);
    const int product = current * data->ProductionModifier;
    const FixedPoint income = ValueManager::NormalizeYields(
        FixedPoint{float(product) * 0.01f}, YIELD_PRODUCTION, analysis.Player);
    const FixedPoint value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
