#pragma once

#include "FAutoArchive.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Simulation/Component.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "Data/VariantKeys.hpp"

namespace GameEffects { class ObjectPool; class Instance; }
namespace Simulation::Modifiers::Events { struct Objects; struct ObjectStream; }
namespace Simulation { struct NpcGame; }
namespace Simulation::YieldMonitor { struct Context; }
namespace Simulation::Components { struct NameCatalog; }
namespace Simulation::CityTransfer { struct World; }
namespace Simulation::TeleportOperations { struct World; }
namespace Simulation::Requirements { struct RelationQueries; }
namespace Simulation::Influence { struct EnvoyEffects; }
namespace Simulation { struct ResourceClimate; }
namespace Simulation::Relics { struct Culture; }
namespace Simulation::Combat { class HealthEffects; }
namespace Simulation::Emergency { struct Events; }

namespace Simulation::Initialization {

// Host callbacks cover only missing managers and queries. The live game
// always supplies the roster and the map component traversal.
struct WorldEffects final : World::Effects {
    explicit WorldEffects(Initializer& game);
    Initializer& game;
    World::Effects* host = nullptr;
    void Run(World::Step) override;
    Hash MapComponentCount() const override;
    void MapComponentTurn(Hash) override;
    void CheckGuarantees(Id, Id) override;
    std::span<const Id> AliveMajors() const override;
    std::optional<Id> PercentVolcanoesActive(Id) const override;
    void ReportVolcano(Id, bool) override;
    bool IsRevealed(Id, Id) const override;
    void NotifyVolcano(Id, Id, Hash) override;
    void CompilePossibleEvents(Id, World::EventChoices&) override;
    void LogPossibleEvents(Id) override;
    void ApplyEvent(const World::PossibleEvent&) override;
    Id DiplomaticFavorPerTurnQ8(Id, bool) const override;
    void ChangeDiplomaticFavor(Id, Id, Id) override;
    bool HasDiscussions() const override;
};

// Data::VariantMap stores scalars and arrays under separate unsigned keys.
// As in the ordinary attribute stream, type declarations belong to the manager.
struct KeyedParameters {
    VariantKeys& manager;
    PlotYield::PropertyMap scalars{}, arrays{};
    bool empty() const;
    void clear();
};

struct EffectWorld;
struct PlayerManagerStream;

// The ordinary simulator bindings borrow their receiver. Keep those references
// stable for the lifetime of a game, including during GameStream::Reset.
struct GameState {
    GameState(Components::Game&, GameCore::Configuration::Game::Instance&, GameCore::Random& map_random, Effects&);
    ~GameState();
    GameState(const GameState&) = delete;
    GameState& operator=(const GameState&) = delete;

    GameCore::Phase::Processor processor;
    GameCore::Random& gameplay;
    VariantKeys default_variants;
    KeyedParameters keyed_parameters{default_variants};
    Messages::PauseState pause;
    Initializer game;
    FAutoArchive archive;
    std::uint64_t& archive_id = archive.getHeader().m_id;
    bool& gameplay_changed;
    // Object identities borrow the live map and outlive the active effects instance.
    void CreateEffects();
    void DestroyEffects();
    void ReleaseEffectWorld(const GameCore::Map::Instance*);
    const Modifiers::Events::ObjectStream* ObjectStream(const PlayerManagerStream*) const;
    std::unique_ptr<EffectWorld> effect_world;
    Modifiers::Events::Objects* effect_objects = nullptr;
    std::unique_ptr<GameEffects::ObjectPool> effect_pool;
    std::unique_ptr<GameEffects::Instance> effects;
    GameCore::Message::Handle map_initialized;
    std::unique_ptr<YieldMonitor::Context> yield_monitor;

    NpcGame* npc = nullptr;
    Influence::EnvoyEffects* quest_envoys = nullptr;
    Emergency::Events* emergency_events = nullptr;
    Relics::Culture* great_works = nullptr;
    ResourceClimate* fuel = nullptr;
    Combat::HealthEffects* health = nullptr;
    CityEndEffects* defenses = nullptr;
    std::optional<ResearchComponents> research;
    CityTransfer::World* transfers = nullptr;
    const Components::NameCatalog* names = nullptr;
    const TeleportOperations::World* history_cities = nullptr;
    const Requirements::RelationQueries* history_relations = nullptr;
    WorldEffects world_effects{game};
    WorldTurnManager world{.gameplay = gameplay, .effects = world_effects, .game = &game};
    void BindWorldTurn(TurnEffects&, World::Effects* host = nullptr);
    void OnMapInitialized(GameCore::Map::Instance*);
};

// A registry can also be used by a standalone initializer.
GameState* OwnedState(Initializer&);
GameCore::Random& EditGameplay(Initializer&) noexcept;

} // namespace Simulation::Initialization
