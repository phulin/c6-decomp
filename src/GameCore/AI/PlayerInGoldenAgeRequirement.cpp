#include "GameCore/AI/PlayerInGoldenAgeRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/PlayerInGoldenAgeRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0940
GameRequirementAnalysis::DataPtr PlayerInGoldenAgeRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0950
bool PlayerInGoldenAgeRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player) return false;
    const GameCore::Game::Eras& gameEras = GameCore::Game::Eras::Get();
    return gameEras.HasGoldenAge(analysis.Player->GetID()) ||
        gameEras.HasHeroicGoldenAge(analysis.Player->GetID());
}

} // namespace GameCore::AI
