#pragma once

#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

namespace Simulation::Initialization { struct StartingGrants; }
namespace Simulation { struct TurnUnit; }
namespace GameCore::Barbarian { struct Manager; }
namespace Simulation::Contact { struct Manager; }
namespace Simulation::Relics { struct Player; }

namespace Simulation::Visibility {

// Borrow the same player, unit and tile collections as the sight manager.
// Signals run synchronously. Keep the visited occupant prefix stable.
struct Discovery {
    Initialization::StartingGrants& units;
    const GameCore::Map::Improvement::Yields& tiles;
    Index continent_count;
    bool clans_active = false;
    GameCore::Barbarian::Manager* barbarians = nullptr;
    Contact::Manager* contacts = nullptr;
    std::array<const Relics::Player*, 64> relic_players{};
    std::function<void(Id, const GameCore::Map::IInstance::Plot*, Id, bool, State, GameCore::Player::ComponentID)> view_plot{};
    std::function<void(Id, const TurnUnit*, const GameCore::Map::IInstance::Plot*, Id, bool, GameCore::Player::ComponentID)> view_unit{};
    std::function<void(Id, Id)> encountered{}, found_continent{};
    std::function<void(const TurnUnit&, const GameCore::Map::IInstance::Plot&)> clan_sighting{};
    std::function<void(const TurnUnit&, Id)> unit_continent{};
    std::function<void(Id, Id, PlotCoord)> found_wonder{};
    std::function<void(const TurnUnit&, Id, PlotCoord)> unit_wonder{};
    std::function<void(Id, Index, PlotCoord)> notify{};
    std::function<void(Id, PlotCoord, Index)> create_relic{};
    std::function<void(Id, PlotCoord)> circumnavigated{};

    [[nodiscard]] std::optional<TurnUnit> GetUnit(GameCore::Player::ComponentID) const;
    [[nodiscard]] bool active_clans() const;
    void VisitCamp(const TurnUnit&, const GameCore::Map::IInstance::Plot*);
    void UnitMoved(const TurnUnit&, PlotCoord previous);
    void after_placement(Id owner, Index unit, PlotCoord previous);
    void ViewUnit(Id viewer, const TurnUnit& unit);
    void ViewUnit(Id viewer, const TurnUnit& unit, Id origin, bool first);
};

} // namespace Simulation::Visibility
