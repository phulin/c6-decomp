#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityEntertainmentEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityEntertainmentEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c06b0
GameEffectAnalysis::AnalysisData* AdjustCityEntertainmentEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    EntertainmentData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5018, 0x33, 0) EntertainmentData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c07a0
bool AdjustCityEntertainmentEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City || !analysis.Player) return false;

    const int amount = static_cast<const EntertainmentData*>(baseData)->m_amount;
    const auto value = ValueManager::AmenityValue(
        *analysis.Player, *analysis.City, amount, FixedPoint{analysis.DiscountRate},
        analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
