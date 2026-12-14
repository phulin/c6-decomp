#pragma once

#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

namespace c6 { struct BarbarianManager; }
namespace c6::contact { struct Manager; }
namespace c6::relics { struct Player; }

namespace c6::visibility {

// Borrow the same player, unit and tile collections as the sight manager.
// Signals run synchronously. Keep the visited occupant prefix stable.
struct Discovery {
    initialization::StartingGrants& units;
    const plot_yield::Rules& tiles;
    Index continent_count;
    bool clans_active = false;
    BarbarianManager* barbarians = nullptr;
    contact::Manager* contacts = nullptr;
    std::array<const relics::Player*, 64> relic_players{};
    std::function<void(Id, const Map::Plot*, Id, bool, State, NotificationTarget)> view_plot{};
    std::function<void(Id, const TurnUnit*, const Map::Plot*, Id, bool, NotificationTarget)> view_unit{};
    std::function<void(Id, Id)> encountered{}, found_continent{};
    std::function<void(const TurnUnit&, const Map::Plot&)> clan_sighting{};
    std::function<void(const TurnUnit&, Id)> unit_continent{};
    std::function<void(Id, Id, PlotCoord)> found_wonder{};
    std::function<void(const TurnUnit&, Id, PlotCoord)> unit_wonder{};
    std::function<void(Id, Index, PlotCoord)> notify{};
    std::function<void(Id, PlotCoord, Index)> create_relic{};
    std::function<void(Id, PlotCoord)> circumnavigated{};

    [[nodiscard]] std::optional<TurnUnit> GetUnit(NotificationTarget) const;
    [[nodiscard]] bool active_clans() const;
    void VisitCamp(const TurnUnit&, const Map::Plot*);
    void UnitMoved(const TurnUnit&, PlotCoord previous);
    void after_placement(Id owner, Index unit, PlotCoord previous);
    void ViewUnit(Id viewer, const TurnUnit& unit);
    void ViewUnit(Id viewer, const TurnUnit& unit, Id origin, bool first);
};

} // namespace c6::visibility
