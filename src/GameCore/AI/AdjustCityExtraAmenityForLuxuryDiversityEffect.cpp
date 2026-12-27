#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityExtraAmenityForLuxuryDiversityEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityExtraAmenityForLuxuryDiversityEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0a90
GameEffectAnalysis::AnalysisData* AdjustCityExtraAmenityForLuxuryDiversityEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        1300, 0x33, 0) LuxuryDiversityData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20c0b80
bool AdjustCityExtraAmenityForLuxuryDiversityEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.City || !analysis.Player) return false;

    const auto* data = static_cast<const LuxuryDiversityData*>(baseData);
    const auto luxuryCount = analysis.City->GetResources().CountLocalResources(
        static_cast<GameCore::ResourceClassTypes>(GameCore::Utilities::MakeHash("RESOURCECLASS_LUXURY")));
    const auto amount = data->m_amount * luxuryCount;
    const auto value = ValueManager::AmenityValue(*analysis.Player, *analysis.City, amount,
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
