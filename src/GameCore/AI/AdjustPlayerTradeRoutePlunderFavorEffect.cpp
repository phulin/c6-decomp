#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPlayerTradeRoutePlunderFavorEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPlayerTradeRoutePlunderFavorEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca300
GameEffectAnalysis::AnalysisData* AdjustPlayerTradeRoutePlunderFavorEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3928, 0x33, 0) TradeData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20ca3f0
bool AdjustPlayerTradeRoutePlunderFavorEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;
    if (analysis.Player->GetID() == analysis.Opponent) return true;

    const auto value = ValueManager::DiscountFixedAmount(
        ValueManager::NormalizePseudoYields(
            FixedPoint{Player::Manager::GetInstance()
                .GetPlayer(analysis.Opponent).GetTrade().CountOutgoingRoutes()},
            GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR, analysis.Player, static_cast<PlayerTypes>(-1)) *
            FixedPoint{data->m_amount} / FixedPoint{2},
        FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
