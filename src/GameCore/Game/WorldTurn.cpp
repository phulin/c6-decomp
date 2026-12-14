#include "GameCore/Game/WorldTurn.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Eras.hpp"

#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <stdexcept>

namespace c6::components {

void HeroesComponent::Initialize() {
    if (manager.world) manager.Initialize(*manager.world);
}

void HeroesComponent::InitializePostLoad() {
    if (manager.world) manager.InitializePostLoad();
}

void HeroesComponent::Uninitialize() { manager.Uninitialize(); }

// Linux XP2 RVA 0x2c051d0
const trade::Manager* TradeComponent::Get(const Game& game) {
    const auto* slot = dynamic_cast<const TradeComponent*>(game.GetComponentByIndex(game.trade_index));
    return slot ? &slot->manager : nullptr;
}

// Linux XP2 RVA 0x2a426a0
void MapComponent::DoTurn() {}

// Linux XP2 RVA 0x2a426b0
void MapComponent::Update() {}

// Linux XP2 RVA 0x27c4170
Hash Map::GetComponentCount() const { return live_count; }

// Linux XP2 RVA 0x2815000
const Component* Map::GetComponentByIndex(Hash index) const {
    return CoreComponentContainer<ComponentEntry>::At(entries, GetComponentCount(), index);
}

// Linux XP2 RVA 0x27c4190
Component* Map::EditComponentByIndex(Hash index) {
    return CoreComponentContainer<ComponentEntry>::At(entries, GetComponentCount(), index);
}

// Linux XP2 RVA 0x2c051f0
trade::Manager* TradeComponent::Edit(Game& game) {
    auto* slot = dynamic_cast<TradeComponent*>(game.EditComponentByIndex(game.trade_index));
    return slot ? &slot->manager : nullptr;
}

// Linux XP2 RVA 0x2c05210
void TradeComponent::RegisterComponent(Game& game, const char* name, Factory factory) {
    game.trade_index = game.RegisterComponent(name, std::move(factory));
    game.trade_hash = initialization::MakeHash(name);
}

} // namespace c6::components

namespace c6::religion {

// Linux XP2 RVA 0x2a15c50
GameReligionComponent* GameReligionComponent::Edit(components::Game& game) {
    return dynamic_cast<GameReligionComponent*>(game.EditComponentByIndex(game.religion_index));
}

// Linux XP2 RVA 0x2a15c70
void GameReligionComponent::RegisterComponent(components::Game& game, const char* name,
                                              components::Factory factory) {
    game.religion_index = game.RegisterComponent(name, std::move(factory));
    game.religion_hash = initialization::MakeHash(name);
}

} // namespace c6::religion

namespace c6::components {

// Linux XP2 RVA 0x26a6e70
quests::Manager* QuestsComponent::Edit(Game& game) {
    auto* slot = dynamic_cast<QuestsComponent*>(game.EditComponentByIndex(game.quests_index));
    return slot ? &slot->manager : nullptr;
}

// Linux XP2 RVA 0x26a6e90
void QuestsComponent::RegisterComponent(Game& game, const char* name, Factory factory) {
    game.quests_index = game.RegisterComponent(name, [&game, create = std::move(factory)] {
        auto component = create();
        if (auto* slot = dynamic_cast<QuestsComponent*>(component.get())) slot->owner = &game;
        return component;
    });
    game.quests_hash = initialization::MakeHash(name);
}

void QuestsComponent::Initialize() {
    manager.Initialize(std::move(manager.definitions), owner != nullptr, owner);
}

void QuestsComponent::Uninitialize() {
    manager.Uninitialize();
}

// Linux XP2 RVA 0x29948d0
eras::GameEras* ErasComponent::Edit(Game& game) {
    auto* slot = dynamic_cast<ErasComponent*>(game.EditComponentByIndex(game.eras_index));
    return slot ? &slot->manager : nullptr;
}

void ErasComponent::Uninitialize() { manager.UnsubscribeFromSignals(); }

// Linux XP2 RVA 0x29948f0
void ErasComponent::RegisterComponent(Game& game, const char* name, Factory factory) {
    game.eras_index = game.RegisterComponent(name, std::move(factory));
    game.eras_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x292a3b0
emergency::Manager* EmergencyComponent::Edit(Game& game) {
    auto* slot = dynamic_cast<EmergencyComponent*>(game.EditComponentByIndex(game.emergency_index));
    return slot ? &slot->manager : nullptr;
}

// Linux XP2 RVA 0x292a3d0
void EmergencyComponent::RegisterComponent(Game& game, const char* name, Factory factory) {
    game.emergency_index = game.RegisterComponent(name, std::move(factory));
    game.emergency_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x2c49ce0
congress::Manager* CongressComponent::Edit(Game& game) {
    auto* slot = dynamic_cast<CongressComponent*>(game.EditComponentByIndex(game.congress_index));
    return slot ? &slot->manager : nullptr;
}

// Linux XP2 RVA 0x2c49d00
void CongressComponent::RegisterComponent(Game& game, const char* name, Factory factory) {
    game.congress_index = game.RegisterComponent(name, std::move(factory));
    game.congress_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x2654b80
heroes::Manager* HeroesComponent::Edit(Game& game) {
    auto* slot = dynamic_cast<HeroesComponent*>(game.EditComponentByIndex(game.heroes_index));
    return slot ? &slot->manager : nullptr;
}

// Linux XP2 RVA 0x2654ba0
void HeroesComponent::RegisterComponent(Game& game, const char* name, Factory factory) {
    game.heroes_index = game.RegisterComponent(name, std::move(factory));
    game.heroes_hash = initialization::MakeHash(name);
}

} // namespace c6::components

namespace c6::initialization {

void GameState::BindWorldTurn(TurnEffects& turns, world::Effects* host) {
    if (host == &world_effects) throw std::invalid_argument("recursive world callbacks");
    world_effects.host = host;
    turns.world = &world;
}

void WorldEffects::Run(world::Step step) {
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

void WorldEffects::CompilePossibleEvents(Id setting, world::EventChoices& choices) {
    if (host) host->CompilePossibleEvents(setting, choices);
    else choices = {};
}

void WorldEffects::LogPossibleEvents(Id setting) {
    if (host) host->LogPossibleEvents(setting);
}

void WorldEffects::ApplyEvent(const world::PossibleEvent& event) {
    if (host) host->ApplyEvent(event);
}

Id WorldEffects::DiplomaticFavorPerTurnQ8(Id player, bool detailed) const {
    return host ? host->DiplomaticFavorPerTurnQ8(player, detailed) : 0;
}

void WorldEffects::ChangeDiplomaticFavor(Id player, Id amount, Id reason) {
    if (host) host->ChangeDiplomaticFavor(player, amount, reason);
}

bool WorldEffects::HasDiscussions() const { return host && host->HasDiscussions(); }

} // namespace c6::initialization

namespace c6::components {

// XP2 pending 0x2a42660
void MapComponent::Construct(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2a42660: push   rbx
    0x2a42661: mov    rbx,rdi
    0x2a42664: call   1ec4670 <CoreComponent<GameCore::Map::IInstance>::CoreComponent(GameCore::Map::IInstance*)@plt>
    0x2a42669: mov    rax,QWORD PTR [rip+0x10d4f80]        # 3b175f0 <vtable for GameCore::Map::Component::IInstance+0x425a0>
    0x2a42670: add    rax,0x10
    0x2a42674: mov    QWORD PTR [rbx],rax
    0x2a42677: pop    rbx
    0x2a42678: ret
    */
    ::xp2::unimplemented(0x2a42660);
}

// XP2 pending 0x2a42680
// XP2 pending 0x2a42690
void MapComponent::Destruct() {
    /* XP2 assembly
    0x2a42680: jmp    1ed2820 <CoreComponent<GameCore::Map::IInstance>::~CoreComponent()@plt>
    */
    /* XP2 assembly
    0x2a42690: ud2
    */
    ::xp2::unimplemented(0x2a42680);
}

// XP2 pending 0x2a426c0
bool MapComponent::RestoreVisualState(GameCore::Map::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x2a426c0: mov    al,0x1
    0x2a426c2: ret
    */
    ::xp2::unimplemented(0x2a426c0);
}

// XP2 pending 0x2a426d0
bool MapComponent::InitializeVisualState(GameCore::Map::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x2a426d0: mov    al,0x1
    0x2a426d2: ret
    */
    ::xp2::unimplemented(0x2a426d0);
}

// XP2 pending 0x2a426e0
bool MapComponent::Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize) {
    /* XP2 assembly
    0x2a426e0: mov    al,0x1
    0x2a426e2: ret
    */
    ::xp2::unimplemented(0x2a426e0);
}

// XP2 pending 0x2a426f0
bool MapComponent::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2a426f0: mov    al,0x1
    0x2a426f2: ret
    */
    ::xp2::unimplemented(0x2a426f0);
}

} // namespace c6::components
