#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDistrictGreatPersonEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c51a0
GameEffectAnalysis::AnalysisData* AdjustDistrictGreatPersonEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    DistrictGppData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto type = processor.GetDefinitionIndex("GreatPersonClassType",
                                                   Definitions::GetGreatPersonClassDefinitions(), UINT32_MAX);
    if (!amount || type == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2656, 0x33, 0) DistrictGppData;
    data->m_amount = amount;
    data->m_gppType = GreatPersonClassTypes(int(type));
    data->m_gppYieldType = PseudoYieldTypes(int(Definitions::GetGreatPersonClassDefinitions()
        .At(type)->GetPseudoYieldReference()->GetCollectionIndex()));
    return data;
}

// Linux XP2 RVA 0x20c52f0
bool AdjustDistrictGreatPersonEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictGppData*>(baseData);
    if (!data) return false;
    if (data->m_gppType == static_cast<GreatPersonClassTypes>(-1)) return true;
    const auto value = ValueManager::DiscountTimedIncomeStream(
        ValueManager::NormalizePseudoYields(FixedPoint{data->m_amount}, data->m_gppYieldType,
            analysis.Player, static_cast<PlayerTypes>(-1)),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI
