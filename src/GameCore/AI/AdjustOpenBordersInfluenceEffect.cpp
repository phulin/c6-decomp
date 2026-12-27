#include "GameCore/AI/AdjustOpenBordersInfluenceEffect.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/AI/AdjustOpenBordersInfluenceEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8ef0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustOpenBordersInfluenceEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20d8f00
bool AdjustOpenBordersInfluenceEffect::Analyze(
    GameModifierAnalysis & analysis, const AnalysisData *, AiMapChanges &) const {
    if (!analysis.Player) return true;

    for (GameCore::Player::Instance * MinorCiv :
         GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMinors()) {
        if (MinorCiv->GetInfluence().GetSuzerain() != analysis.Player->GetID()) {
            analysis.ExpectedBonusValue += 10;
        }
    }
    return true;
}

} // namespace GameCore::AI
