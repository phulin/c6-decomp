#include "GameCore/AI/PlayerInGoldenAgeRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0940
GameRequirementAnalysis::DataPtr PlayerInGoldenAgeRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0950
bool PlayerInGoldenAgeRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || !analysis.Player->game) return false;
    const auto* components = analysis.Player->game->components;
    const auto* eras = components ? Game::Eras::Get(*components) : nullptr;
    return eras && (eras->HasGoldenAge(analysis.Player->GetID()) ||
                    eras->HasHeroicGoldenAge(analysis.Player->GetID()));
}

} // namespace GameCore::AI
