#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPlayerTradeRouteFavorEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPlayerTradeRouteFavorEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca0f0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerTradeRouteFavorEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8455, 0x33, 0) TradeData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20ca1e0
bool AdjustPlayerTradeRouteFavorEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;

    if (analysis.Player && analysis.Opponent != static_cast<PlayerTypes>(-1) &&
        analysis.Player->GetID() != analysis.Opponent) {
        const auto& tradeManager = GameCore::Trade::Manager::Get();
        const int routesToOpponent = tradeManager.CountOutgoingRoutesTo(
            analysis.Player->GetID(), analysis.Opponent);
        const FixedPoint discounted = ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizePseudoYields(
                FixedPoint{routesToOpponent}, GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR,
                analysis.Player, static_cast<PlayerTypes>(-1)) * FixedPoint{data->m_amount},
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += discounted.AsInt();
    }
    return true;
}

} // namespace GameCore::AI
