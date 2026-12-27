#include "Platform/Memory.hpp"
#include "GameCore/AI/PlayerTokenForTradeRouteEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/PlayerTokenForTradeRouteEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cadf0
GameCore::AI::GameEffectAnalysis::AnalysisData * PlayerTokenForTradeRouteEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4122, 0x33, 0) PlayerTokenForTradeRouteData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20caee0
bool PlayerTokenForTradeRouteEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const PlayerTokenForTradeRouteData*>(baseData);
    if (!analysis.Player) return true;

    const int estimatedTokenValueAsGold =
        analysis.Player->GetInfluence().GetPointsThreshold() * data->m_amount;
    const auto value = ValueManager::NormalizePseudoYields(
        FixedPoint{estimatedTokenValueAsGold}, PSEUDOYIELD_INFLUENCE,
        analysis.Player, static_cast<PlayerTypes>(-1));
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
