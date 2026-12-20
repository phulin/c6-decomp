#include "GameCore/City/Transfer.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/CityIsOwnerCapitalContinentRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef070
GameRequirementAnalysis::DataPtr CityIsOwnerCapitalContinentRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef080
bool CityIsOwnerCapitalContinentRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.City) return false;
    const auto owner = analysis.City->GetOwner();
    if (owner == -1) return false;
    const auto& player = Context::Globals::GetPlayer(PlayerTypes(owner));
    const auto* cities = player.GetCities();
    if (!cities) return false;
    const auto& placement = player.roster->player.world.cities;
    if (!Simulation::Elimination::World::GetCapitalCity(player, placement, owner)) return true;
    const auto* map = Context::Globals::GetMap();
    const auto* site = map ? analysis.City->GetPlot(map->grid) : nullptr;
    return site && cities->home_continent == map->BorrowPlot(site->index)->tile().GetContinentType();
}

} // namespace GameCore::AI
