#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDuplicateInfluenceTokenRivalEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDuplicateInfluenceTokenRivalEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8a10
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustDuplicateInfluenceTokenRivalEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TokenData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            7878, 0x33, 0) TokenData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d8b00
bool AdjustDuplicateInfluenceTokenRivalEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const TokenData*>(baseData);
    if (!analysis.Player) return true;
    if (!analysis.Player->GetInfluence().CanGiveInfluence()) return true;

    int pointsThreshold = 30;
    if (analysis.Player) pointsThreshold = analysis.Player->GetInfluence().GetPointsThreshold();

    for (GameCore::Player::Instance* MinorCiv :
         GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMinors()) {
        if (MinorCiv->GetInfluence().GetSuzerain() == static_cast<GameCore::PlayerTypes>(-1)) continue;

        const GameCore::Player::Instance& suz = GameCore::Context::Globals::GetPlayer(
            MinorCiv->GetInfluence().GetSuzerain());
        if (analysis.Player->GetCulture().GetCurrentGovernment() ==
            suz.GetCulture().GetCurrentGovernment()) continue;

        const int estimatedTokenValueAsGold = data->m_Amount * pointsThreshold;
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizePseudoYields(
                GameCore::FixedPoint{estimatedTokenValueAsGold}, GameCore::PSEUDOYIELD_INFLUENCE,
                analysis.Player, static_cast<GameCore::PlayerTypes>(-1)),
            GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
