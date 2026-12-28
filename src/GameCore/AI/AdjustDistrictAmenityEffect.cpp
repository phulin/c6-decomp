#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDistrictAmenityEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDistrictAmenityEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c5020
GameEffectAnalysis::AnalysisData* AdjustDistrictAmenityEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    DistrictAmenityData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6465, 0x33, 0) DistrictAmenityData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c5110
bool AdjustDistrictAmenityEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData || !analysis.City || !analysis.Player) return false;

    const auto* data = static_cast<const DistrictAmenityData*>(baseData);
    const auto value = ValueManager::AmenityValue(*analysis.Player, *analysis.City,
        data->m_amount, FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
        analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
