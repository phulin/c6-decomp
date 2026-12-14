#pragma once

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Unit/Activation.hpp"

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
    builder::World build;
    unit_operations::Definitions rows{{{skip_turn::move_to_hash}, {builder::BuildImprovement::GetOperationHash()}}};
    unit_operations::Registry handlers{rows};
    unit_operations::Cache cache;
    ResourceClimate climate;
    struct Experience {
        PlayerPromotions promotions;
        bool ready = false, notify = false;
        UnitExperience state;
        Experience(Unit& unit, Random& random)
            : promotions{random, 5, {}, {}}, state(UnitExperience::Create(unit, promotions, ready, notify)) {}
    };
    std::map<Unit*, Experience> experience;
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
    HotseatUnits(found_city::World&, messages::Context&, player_operations::Effects&, std::int32_t mining);
    void add(city_transfer::Roster&, const found_city::Record&);
    bool improve(Id, Hash, Id type);
    bool move(Id, Hash, Id plot);
    void inspect(Id, std::ostream&) const;
};

} // namespace c6
