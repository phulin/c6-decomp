#include "GameCore/AI/CityHasGovernorRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "Simulation/Components/Game.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20eebb0
GameRequirementAnalysis::DataPtr CityHasGovernorRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20eebc0
bool CityHasGovernorRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.City) return false;
    if (analysis.Governor != GovernorTypes{-1}) return true;
    const auto id = analysis.City->GetOwner();
    const auto* game = analysis.Player ? analysis.Player->game : nullptr;
    if (!game && analysis.City->districts.world) game = &analysis.City->districts.world->grants.game;
    const Player::Governors* titles = nullptr;
    if (game && game->components)
        if (auto* registry = game->components->ActiveManager())
            titles = Player::Governors::Get(*registry, id);
    if (!titles) {
        const auto* owner = analysis.Player && analysis.Player->GetID() == id ? analysis.Player :
                            game ? game->GetPlayer(id) : nullptr;
        const auto* upkeep = owner ? owner->active_upkeep() : nullptr;
        if (upkeep) titles = upkeep->governors;
    }
    return titles && titles->GetAssignedGovernor(analysis.City->key);
}

} // namespace GameCore::AI
