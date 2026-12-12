#pragma once

#include "c6/turn.hpp"

#include <functional>
#include <map>
#include <span>
#include <vector>

namespace c6 {

struct CaptureDefinition {
    bool outside_territory = false;
    bool capturable = false;
    std::int32_t air_slots = 0;
};

struct CapturePlot {
    std::int32_t type = -1, improvement_owner = -1;
    // The caller resolves the owning city independently of improvement ownership.
    bool has_owning_city = false, improvement_is_parent = false;
    std::vector<NotificationTarget> children{};
    std::vector<TurnUnit*> layer_zero{};
};

struct ImprovementCapture {
    using Id = std::int32_t;
    Id player;
    bool major;
    const Map& map;
    std::vector<Id> improvement_plots{};
    std::map<Id, CaptureDefinition> definitions{};
    std::map<Id, CapturePlot> plots{};
    std::function<bool(Id other)> at_war{};
    std::function<TurnUnit*(NotificationTarget)> find_unit{};
    std::function<bool(TurnUnit&, const Map::Plot&, bool)> try_rebase{};
    std::function<void(Id owner, std::uint32_t type, PlotCoord)> notify{};
    std::function<void(TurnUnit&, bool delayed, Id killer)> kill{};
    // Subscribes to both builder writes. Keep the plot view live across them.
    std::function<void(PlotCoord, Id type, Id owner, Id city, bool)> set_improvement{};

    [[nodiscard]] std::span<const Id> GetImprovementPlots() const noexcept;
    [[nodiscard]] bool IsOccupiedByEnemy(Id index, bool major_only) const;
    [[nodiscard]] bool IsOccupiedByEnemy(Id index) const;
    [[nodiscard]] Id GetOccupyingPlayer(Id index) const;
    static void HandleImprovementVisResets(Id player) noexcept;
    void ExecuteImprovementCaptures();
};

} // namespace c6
