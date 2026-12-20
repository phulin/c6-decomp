#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Map/Player/Visibility/Instance.hpp"

namespace Simulation::PlotYield { struct Player; }
namespace GameCore::Map::Improvement { struct Builder; }
namespace Simulation::Wonders { struct World; }

namespace Simulation::ResourceReveal {

using Id = std::int32_t;
using Hash = std::uint32_t;
using Plot = GameCore::Map::IInstance::Plot;

}

namespace GameCore::Map::Resource {

struct Builder {
    Simulation::Initialization::Initializer& game;
    GameCore::Map::Player::Visibility::Manager& sight;
    GameCore::Map::Improvement::Yields& rules;
    // Signal at +0x12c0 carries the raw plot resource even when still hidden.
    std::function<void(Simulation::ResourceReveal::Id player, Simulation::ResourceReveal::Id resource)> resource_revealed{};
    std::function<void(Simulation::ResourceReveal::Hash event, Simulation::PlotCoord, std::optional<Simulation::ResourceReveal::Id>)> report{};

    // The visibility manager must outlive the binding on Rules.
    Builder(Simulation::Initialization::Initializer&, GameCore::Map::Player::Visibility::Manager&, GameCore::Map::Improvement::Yields&);
    bool RestoreVisibility(const Simulation::ResourceReveal::Plot&) const;
    bool RestoreVisibility() const;
    bool SwapVisibility(Simulation::ResourceReveal::Id previous) const;
    bool UpdateRevealedAt(const Simulation::ResourceReveal::Plot*, Simulation::ResourceReveal::Id player);
    [[nodiscard]] bool IsStartingPlot(const Simulation::ResourceReveal::Plot&) const;
    [[nodiscard]] bool CanHaveResource(const Simulation::ResourceReveal::Plot*, Simulation::ResourceReveal::Id resource, bool replace,
                                       const Simulation::Wonders::World& land) const;

public:
    // XP2 declaration 0x2d0c760
    bool RestoreVisualState(const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d0c860
    bool RestoreVisualState();
};

} // namespace GameCore::Map::Resource

namespace Simulation::ResourceReveal {

// One listener per player. The viewer is the mutable player in the same Rules slot.
struct Resources {
    GameCore::Map::Resource::Builder& reveal;
    GameCore::Map::Improvement::Builder& build;
    Id player;
    PlotYield::Player& viewer;
    std::function<void(Id player, Id resource)> unlocked{};
    std::function<void(Id player, Id resource, const Plot&)> found{};
    std::function<void(Id player, Hash notification, PlotCoord, Id resource)> notify{};

    void RevealResourceOnVisibleTiles(Id resource);
    void SetFreeResourceVisibility(Id resource);
    void OnPlayerTechResearched(Id source, Id tech);
    void OnPlayerCivicCulturevated(Id source, Id civic);

private:
    void unlock(Id resource);
};

} // namespace Simulation::ResourceReveal
