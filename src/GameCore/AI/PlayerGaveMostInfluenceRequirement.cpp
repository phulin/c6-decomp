#include "GameCore/AI/PlayerGaveMostInfluenceRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/AI/PlayerGaveMostInfluenceRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f08b0
GameRequirementAnalysis::DataPtr PlayerGaveMostInfluenceRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f08c0
bool PlayerGaveMostInfluenceRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Opponent == GameCore::PlayerTypes::NO_PLAYER || !analysis.Player) return false;
    const GameCore::Player::Instance& opponent =
        GameCore::Player::Manager::GetInstance().GetPlayer(analysis.Opponent);
    return opponent.GetInfluence().GetMostTokensReceived() <
        opponent.GetInfluence().GetTokensReceived(analysis.Player->GetID()) + analysis.Count;
}

} // namespace GameCore::AI
