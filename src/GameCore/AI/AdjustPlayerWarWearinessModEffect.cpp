#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPlayerWarWearinessModEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPlayerWarWearinessModEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20db8c0
GameEffectAnalysis::AnalysisData* AdjustPlayerWarWearinessModEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    WarWearinessData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool domestic = processor.GetBooleanValue("Domestic", false);
    const bool enemy = processor.GetBooleanValue("Enemy", false);
    const bool overall = processor.GetBooleanValue("Overall", false);
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const bool applies = overall || enemy || domestic;
    if (!applies || !amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8695, 0x33, 0) WarWearinessData;
    data->m_Amount = amount;
    data->m_Halved = !overall && (enemy != domestic);
    return data;
}

// Linux XP2 RVA 0x20dba60
bool AdjustPlayerWarWearinessModEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const WarWearinessData*>(baseData);
    if (!analysis.Player) return true;

    for (const auto& thiscity : analysis.Player->GetCities()) {
        const int weariness =
            analysis.Player->GetDiplomacy().GetCityWarWeariness(&thiscity);
        float amenitiesSaved = static_cast<float>(weariness) *
            (1.0f + static_cast<float>(data->m_Amount) * -0.01f);
        if (data->m_Halved) amenitiesSaved *= 0.5f;

        analysis.ExpectedBonusValue += ValueManager::AmenityValue(
            *analysis.Player, thiscity, static_cast<int>(amenitiesSaved),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
