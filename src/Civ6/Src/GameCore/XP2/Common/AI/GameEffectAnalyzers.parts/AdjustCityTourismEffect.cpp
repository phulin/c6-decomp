#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityTourismEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c28a0
GameEffectAnalysis::AnalysisData* AdjustCityTourismEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    CityTourismData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("ScalingFactor", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1866, 0x33, 0) CityTourismData;
        data->m_multiplier = float(amount) * 0.01f;
        data->m_improvement = static_cast<ImprovementTypes>(
            processor.GetDefinitionIndex("ImprovementType", Definitions::GetImprovementDefinitions(), UINT32_MAX));
        data->m_greatWorkType = static_cast<GreatWorkObjectTypes>(
            processor.GetDefinitionIndex("GreatWorkObjectType", Definitions::GetGreatWorkObjectTypeDefinitions(), UINT32_MAX));
        data->m_effectsWonders = processor.GetBooleanValue("BoostsWonders", false);
    }
    return data;
}

// Linux XP2 RVA 0x20c2a80
bool AdjustCityTourismEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityTourismData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;

    FixedPoint extraTourism{0};
    if (data->m_greatWorkType != static_cast<GreatWorkObjectTypes>(-1)) {
        const auto& gwDefs = Definitions::GetGreatWorkObjectTypeDefinitions();
        (void)gwDefs;
        const int numGreatWorks = analysis.City->GetBuildings().GetNumGreatWorks(data->m_greatWorkType);
        if (numGreatWorks > 0) {
            const int baseTourism = analysis.City->GetBuildings().GetTourismFromGreatWorks(false) / numGreatWorks;
            extraTourism += data->m_multiplier * FixedPoint{baseTourism};
        }
    }

    const FixedPoint tourismBonus = ValueManager::NormalizePseudoYields(
        extraTourism, GameCore::PSEUDOYIELD_TOURISM, analysis.Player, static_cast<PlayerTypes>(-1));
    const auto value = ValueManager::DiscountTimedIncomeStream(
        tourismBonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
