#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPolicyAmenityEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca6a0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPolicyAmenityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3988, 0x33, 0) PolicyAmenityData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20ca790
bool AdjustPolicyAmenityEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PolicyAmenityData*>(baseData);
    if (!data || !analysis.City || !analysis.Player) return false;
    const auto value = ValueManager::AmenityValue(*analysis.Player, *analysis.City, data->m_amount,
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

} // namespace GameCore::AI
