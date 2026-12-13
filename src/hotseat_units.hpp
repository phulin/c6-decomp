#pragma once

#include "c6/city_transfer.hpp"
#include "c6/messages.hpp"
#include "c6/unit_activation.hpp"

namespace c6 {

// Local scenario bindings, one singleton formation per human. All actors
// borrow the units, operations and formation caches owned by StartingGrants.
class HotseatUnits final : public skip_turn::Effects {
    using Id = std::int32_t;
    using Hash = std::uint32_t;
    using Unit = initialization::StartingUnit;

    found_city::World& cities;
    initialization::StartingGrants& grants;
    const Map& map;
    messages::Context& messages;
    player_operations::Effects& effects;
    unit_operations::Definitions rows{{{skip_turn::move_to_hash}}};
    unit_operations::Registry handlers{rows};
    unit_operations::Cache cache;
    ResourceClimate climate;
    std::vector<movement::Plot> plots;
    std::vector<std::vector<const movement::Unit*>> occupants;

    struct Actor {
        Unit& unit;
        movement::Player& player;
        movement::Unit& moving;
        movement::Formation& group;
        skip_turn::Context context;
        skip_turn::FormationState formation;
        movement::Placement placement;
        movement::Movement paths{{false, true}};
        skip_turn::MoveServices services;
        skip_turn::Manager manager;
        TurnUnit turn;
        UnitActivation maintenance;
        UnitStart start;
        UnitDecision decision;

        Actor(HotseatUnits&, Unit&, city_transfer::Roster&);
    };
    std::map<Id, Actor> actors;
    skip_turn::Manager* find(Id, Hash);
    const movement::Plot& tile(PlotCoord);
    movement::Occupants stack(PlotCoord, Id layer);
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
    void Send(Id, Hash, skip_turn::Event) override {}
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id id) override { effects.UpdateEndTurnBlockingState(id); }

public:
    HotseatUnits(found_city::World&, messages::Context&, player_operations::Effects&);
    void add(city_transfer::Roster&, const found_city::Record&);
    void refresh(Id, PlayerDecisions&);
    bool move(Id, Hash, Id plot);
    void inspect(Id, std::ostream&) const;
};

} // namespace c6
