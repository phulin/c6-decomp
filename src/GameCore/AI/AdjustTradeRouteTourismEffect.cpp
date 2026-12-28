#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustTradeRouteTourismEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustTradeRouteTourismEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d9670
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustTradeRouteTourismEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6072, 0x33, 0) TradeData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d9760
bool AdjustTradeRouteTourismEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;

    for (GameCore::Player::Instance* majorCiv :
         GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMajors()) {
        if (!GameCore::Trade::Manager::Get().HasAnyRoute(
                analysis.Player->GetID(), majorCiv->GetID())) continue;

        const FixedPoint tourismAmount = analysis.Player->GetCulture().ComputeTourismOn(majorCiv->GetID());
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizePseudoYields(
                tourismAmount * FixedPoint{data->m_amount} * FixedPoint{0.01f},
                GameCore::PSEUDOYIELD_TOURISM, analysis.Player, static_cast<GameCore::PlayerTypes>(-1)),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
