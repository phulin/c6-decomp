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
#include "au/GameCore/AI/AdjustGreatPersonPtsEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c6260
GameEffectAnalysis::AnalysisData* AdjustGreatPersonPtsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GreatPersonData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto type = processor.GetDefinitionIndex(
        "GreatPersonClassType", Definitions::GetGreatPersonClassDefinitions(), UINT32_MAX);
    if (!amount || type == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6349, 0x33, 0) GreatPersonData;
    data->m_amount = amount;
    data->m_greatPerson = GreatPersonClassTypes(int(type));
    return data;
}

// Linux XP2 RVA 0x20c6390
bool AdjustGreatPersonPtsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const GreatPersonData*>(baseData);
    const auto& greatpersonDefs = Definitions::GetGreatPersonClassDefinitions();
    const auto pseudoYield = PseudoYieldTypes(greatpersonDefs.Find(unsigned(data->m_greatPerson))
        ->GetPseudoYieldReference()->GetCollectionIndex());
    FixedPoint bonusPoints = ValueManager::NormalizePseudoYields(
        data->m_amount, pseudoYield, analysis.Player, PlayerTypes::NO_PLAYER);
    analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountIncomeStream(
        bonusPoints, analysis.DiscountRate, analysis.TimeHorizon).AsInt());
    return true;
}

} // namespace GameCore::AI
