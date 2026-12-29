#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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
    const int product = district->GetYield(YIELD_PRODUCTION) * data->ProductionModifier;
    const FixedPoint income = ValueManager::NormalizeYields(
        FixedPoint{float(product) * 0.01f}, YIELD_PRODUCTION, analysis.Player);
    const FixedPoint value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
