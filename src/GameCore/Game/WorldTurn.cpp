#include "GameCore/Game/Instance/Initialization.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/TurnEffects.hpp"

#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/Initialization.hpp"

#include <stdexcept>

namespace Simulation::Initialization {

void GameState::BindWorldTurn(TurnEffects& turns, World::Effects* host) {
    if (host == &world_effects) throw std::invalid_argument("recursive world callbacks");
    world_effects.host = host;
    turns.world = &world;
}

void WorldEffects::Run(World::Step step) {
    if (host) host->Run(step);
}

Hash WorldEffects::MapComponentCount() const {
    auto* map = game.components->map.get();
    return map ? map->GetComponentCount() : 0;
}

void WorldEffects::MapComponentTurn(Hash index) {
    if (host) host->MapComponentTurn(index);
}

void WorldEffects::CheckGuarantees(Id era, Id player) {
    if (host) host->CheckGuarantees(era, player);
}

std::span<const Id> WorldEffects::AliveMajors() const { return game.GetAliveMajors(); }

std::optional<Id> WorldEffects::PercentVolcanoesActive(Id setting) const {
    return host ? host->PercentVolcanoesActive(setting) : std::nullopt;
}

void WorldEffects::ReportVolcano(Id plot, bool flag) {
    if (host) host->ReportVolcano(plot, flag);
}

bool WorldEffects::IsRevealed(Id player, Id plot) const {
    return host && host->IsRevealed(player, plot);
}

void WorldEffects::NotifyVolcano(Id player, Id plot, Hash type) {
    if (host) host->NotifyVolcano(player, plot, type);
}

void WorldEffects::CompilePossibleEvents(Id setting, World::EventChoices& choices) {
    if (host) host->CompilePossibleEvents(setting, choices);
    else choices = {};
}

void WorldEffects::LogPossibleEvents(Id setting) {
    if (host) host->LogPossibleEvents(setting);
}

void WorldEffects::ApplyEvent(const World::PossibleEvent& event) {
    if (host) host->ApplyEvent(event);
}

Id WorldEffects::DiplomaticFavorPerTurnQ8(Id player, bool detailed) const {
    return host ? host->DiplomaticFavorPerTurnQ8(player, detailed) : 0;
}

void WorldEffects::ChangeDiplomaticFavor(Id player, Id amount, Id reason) {
    if (host) host->ChangeDiplomaticFavor(player, amount, reason);
}

bool WorldEffects::HasDiscussions() const { return host && host->HasDiscussions(); }

} // namespace Simulation::Initialization
