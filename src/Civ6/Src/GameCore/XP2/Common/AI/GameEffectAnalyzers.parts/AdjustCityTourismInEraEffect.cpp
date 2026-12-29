#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityTourismInEraEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2dc0
GameEffectAnalysis::AnalysisData* AdjustCityTourismInEraEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    CityTourismData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int modifier = processor.GetNumericValue("Modifier", 0).AsInt();
    if (modifier) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4444, 0x33, 0) CityTourismData;
        data->m_multiplier = modifier;
        data->m_era = static_cast<EraTypes>(
            processor.GetDefinitionIndex("MinimumEra", Definitions::GetEraDefinitions(), UINT32_MAX));
    }
    return data;
}

// Linux XP2 RVA 0x20c2ef0
bool AdjustCityTourismInEraEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityTourismData*>(baseData);
    if (!data) return false;
    if (!analysis.City || (!analysis.Player && data->m_era != static_cast<EraTypes>(-1))) return true;

    const int currentTourism = analysis.City->GetCulture().GetReligiousTourism() +
        analysis.City->GetCulture().GetNonreligiousTourism();
    FixedPoint bonus{float(data->m_multiplier) * 0.01f * float(currentTourism)};

    float eraMultiplier = 1.0f;
    if (data->m_era != static_cast<EraTypes>(-1)) {
        const int eraDifference = int(data->m_era) - int(analysis.Player->GetEra());
        eraMultiplier = std::max(1.0f - 0.1f * float(eraDifference), 1.0f);
    }
    bonus *= FixedPoint{eraMultiplier};
    bonus = ValueManager::NormalizePseudoYields(
        bonus, GameCore::PSEUDOYIELD_TOURISM, analysis.Player, static_cast<PlayerTypes>(-1));
    analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
        bonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
    return true;
}

} // namespace GameCore::AI
