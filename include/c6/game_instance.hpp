#pragma once

#include "c6/auto_archive.hpp"
#include "c6/game_components.hpp"
#include "c6/initialization.hpp"
#include "c6/map_signal.hpp"
#include "c6/messages.hpp"
#include "c6/modifiers.hpp"
#include "c6/variant_keys.hpp"

namespace c6::initialization {

// Host callbacks cover only missing managers and queries. The live game
// always supplies the roster and the map component traversal.
struct WorldEffects final : world::Effects {
    explicit WorldEffects(Initializer& game) : game(game) {}
    Initializer& game;
    world::Effects* host = nullptr;
    void Run(world::Step) override;
    Hash MapComponentCount() const override;
    void MapComponentTurn(Hash) override;
    void CheckGuarantees(Id, Id) override;
    std::span<const Id> AliveMajors() const override;
    std::optional<Id> PercentVolcanoesActive(Id) const override;
    void ReportVolcano(Id, bool) override;
    bool IsRevealed(Id, Id) const override;
    void NotifyVolcano(Id, Id, Hash) override;
    void CompilePossibleEvents(Id, world::EventChoices&) override;
    void LogPossibleEvents(Id) override;
    void ApplyEvent(const world::PossibleEvent&) override;
    Id DiplomaticFavorPerTurnQ8(Id, bool) const override;
    void ChangeDiplomaticFavor(Id, Id, Id) override;
    bool HasDiscussions() const override;
};

// Data::VariantMap stores scalars and arrays under separate unsigned keys.
// As in the ordinary attribute stream, type declarations belong to the manager.
struct KeyedParameters {
    VariantKeys& manager;
    plot_yield::PropertyMap scalars{}, arrays{};
    bool empty() const { return scalars.empty() && arrays.empty(); }
    void clear() {
        scalars.clear();
        arrays.clear();
    }
};

// The ordinary simulator bindings borrow their receiver. Keep those references
// stable for the lifetime of a game, including during GameStream::Reset.
struct GameState {
    GameState(components::Game&, Configuration&, Random& map_random, Effects&);
    GameState(const GameState&) = delete;
    GameState& operator=(const GameState&) = delete;

    Processor processor;
    Random gameplay;
    VariantKeys default_variants;
    KeyedParameters keyed_parameters{default_variants};
    messages::PauseState pause;
    Initializer game;
    AutoArchive archive;
    std::uint64_t& archive_id = archive.id;
    bool& gameplay_changed;
    std::unique_ptr<modifiers::ModifierSystem> effects;
    MessageHandle map_initialized;

    WorldEffects world_effects{game};
    WorldTurnManager world{.gameplay = gameplay, .effects = world_effects, .game = &game};
    void BindWorldTurn(TurnEffects&, world::Effects* host = nullptr);
    void OnMapInitialized(map::Instance*);
};

// A registry can also be used by a standalone initializer.
GameState* OwnedState(Initializer&);
Random& EditGameplay(Initializer&) noexcept;

} // namespace c6::initialization

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
namespace GameCore::Message::SignalBase {
struct ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink {
public:
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Next;  // offset 0x0
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink * Prev;  // offset 0x8
    GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction Function;  // offset 0x10
    int RefCount;  // offset 0x40
    // XP2 declaration 0x268eb20
    SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf);
    // XP2 declaration 0x268ed70
    ~SignalLink();
    // XP2 declaration 0x268eb40
    void Inc_Ref();
    // XP2 declaration 0x268ed00
    void Dec_Ref();
    // XP2 declaration 0x268ed30
    void Unlink();
    // XP2 declaration 0x2695e80
    size_t AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback);
    // No separate body
    bool RemoveSibling(size_t);
};
}
#endif // XP2 scaffold
