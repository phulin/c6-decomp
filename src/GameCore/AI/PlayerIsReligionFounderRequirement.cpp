#include "GameCore/AI/PlayerIsReligionFounderRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f00b0
GameRequirementAnalysis::DataPtr PlayerIsReligionFounderRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f00c0
bool PlayerIsReligionFounderRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Religion == ReligionTypes{-1}) return true;
    if (!analysis.Player) return false;
    const auto* faith = analysis.Player->GetReligion();
    const auto* game = Context::Globals::GetGame();
    const auto* religions = game && game->components ? Game::Religion::Get(*game->components) : nullptr;
    return faith && religions && faith->IsReligionCreatedBy(int(analysis.Religion), analysis.Player->GetID(), *religions);
}

} // namespace GameCore::AI
