#include "GameCore/Game/WorldTurn.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/TurnEffects.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Context/Globals.hpp"

#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/Initialization.hpp"

#include <stdexcept>

namespace Simulation::Components {

void HeroesComponent::Initialize() {
    if (manager.world) manager.Initialize(GameCore::Context::Globals::EditGame(), *manager.world);
}

void HeroesComponent::InitializePostLoad() {
    if (manager.world) manager.InitializePostLoad();
}

void HeroesComponent::Uninitialize() { manager.Uninitialize(); }

}

namespace GameCore::Map::Component {

// Linux XP2 RVA 0x2a426a0
void IInstance::DoTurn() {}

// Linux XP2 RVA 0x2a426b0
void IInstance::Update() {}

} // namespace GameCore::Map::Component

namespace Simulation::Components {

// Linux XP2 RVA 0x2654b80
GameCore::Game::HeroesManager* HeroesComponent::Edit(Game& game) {
    auto* slot = dynamic_cast<HeroesComponent*>(game.EditComponentByIndex(game.heroes_index));
    return slot ? &slot->manager : nullptr;
}

// Linux XP2 RVA 0x2654ba0
void HeroesComponent::RegisterComponent(Game& game, const char* name, Factory factory) {
    game.heroes_index = game.RegisterComponent(name, std::move(factory));
    game.heroes_hash = GameCore::Utilities::MakeHash(name);
}

} // namespace Simulation::Components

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

namespace GameCore::Map::Component {

// Linux XP2 RVA 0x2a42660
IInstance::IInstance(GameCore::Map::IInstance* parent) : CoreComponent(parent) {}

// Linux XP2 RVA 0x2a42680
// Linux XP2 RVA 0x2a42690
IInstance::~IInstance() = default;

// XP2 pending 0x2a426c0
bool IInstance::RestoreVisualState(GameCore::Map::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x2a426c0: mov    al,0x1
    0x2a426c2: ret
    */
    ::xp2::unimplemented(0x2a426c0);
}

// XP2 pending 0x2a426d0
bool IInstance::InitializeVisualState(GameCore::Map::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x2a426d0: mov    al,0x1
    0x2a426d2: ret
    */
    ::xp2::unimplemented(0x2a426d0);
}

// XP2 pending 0x2a426e0
bool IInstance::Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize) {
    /* XP2 assembly
    0x2a426e0: mov    al,0x1
    0x2a426e2: ret
    */
    ::xp2::unimplemented(0x2a426e0);
}

// XP2 pending 0x2a426f0
bool IInstance::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2a426f0: mov    al,0x1
    0x2a426f2: ret
    */
    ::xp2::unimplemented(0x2a426f0);
}

} // namespace GameCore::Map::Component
