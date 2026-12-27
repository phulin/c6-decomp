#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityRangeStrikeEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityRangeStrikeEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c20f0
GameEffectAnalysis::AnalysisData* AdjustCityRangeStrikeEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        1716, 0x33, 0) CityRangeStrikeData;
    data->m_multiplier = amount;
    return data;
}

// Linux XP2 RVA 0x20c21e0
bool AdjustCityRangeStrikeEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityRangeStrikeData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;

    if (analysis.City->GetDistrict().GetAttackStrength(false).AsInt() > 0) {
        const int multiplier = data->m_multiplier;
        analysis.ExpectedBonusValue +=
            analysis.City->GetDistrict().GetAttackStrength(false).AsInt() * multiplier / 100;
    }
    return true;
}

} // namespace GameCore::AI
