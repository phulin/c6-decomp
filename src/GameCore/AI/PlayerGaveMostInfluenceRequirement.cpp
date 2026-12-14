#include "GameCore/AI/PlayerGaveMostInfluenceRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f08b0
GameRequirementAnalysis::DataPtr PlayerGaveMostInfluenceRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f08c0
bool PlayerGaveMostInfluenceRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Opponent == PlayerTypes{-1} || !analysis.Player) return false;
    const auto* envoys = analysis.Player->game->GetSignals().envoys;
    const int recipient = int(analysis.Opponent);
    if (!envoys || !envoys->players.contains(recipient)) return false;
    const int most = envoys->GetMostTokensReceived(recipient);
    const int received = envoys->GetTokensReceived(recipient, analysis.Player->GetID());
    return int(unsigned(received) + analysis.Count) > most;
}

} // namespace GameCore::AI
