#pragma once

#include "c6/plot_yield.hpp"
#include "c6/visibility.hpp"

namespace c6::builder { struct World; }
namespace c6::wonders { struct World; }

namespace c6::resource_reveal {

using Id = std::int32_t;
using Hash = std::uint32_t;
using Plot = Map::Plot;

struct Builder {
    initialization::Initializer& game;
    visibility::Manager& sight;
    plot_yield::Rules& rules;
    // Signal at +0x12c0 carries the raw plot resource even when still hidden.
    std::function<void(Id player, Id resource)> resource_revealed{};
    std::function<void(Hash event, PlotCoord, std::optional<Id>)> report{};

    // The visibility manager must outlive the binding on Rules.
    Builder(initialization::Initializer&, visibility::Manager&, plot_yield::Rules&);
    bool RestoreVisibility(const Plot&) const;
    bool RestoreVisibility() const;
    bool SwapVisibility(Id previous) const;
    bool UpdateRevealedAt(const Plot*, Id player);
    [[nodiscard]] bool IsStartingPlot(const Plot&) const;
    [[nodiscard]] bool CanHaveResource(const Plot*, Id resource, bool replace,
                                       const wonders::World& land) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::Resource::Builder
public:
    // XP2 declaration 0x2d0c860
    bool RestoreVisualState();
    // XP2 declaration 0x2d0c760
    bool RestoreVisualState(const GameCore::Map::Plot::Instance * pkPlot);
#endif // XP2 scaffold
};

// One listener per player. The viewer is the mutable player in the same Rules slot.
struct Resources {
    Builder& reveal;
    builder::World& build;
    Id player;
    plot_yield::Player& viewer;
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

} // namespace c6::resource_reveal
