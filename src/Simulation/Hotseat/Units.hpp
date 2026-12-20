#pragma once

#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace Simulation {

// Local scenario bindings, one singleton formation per human. All actors
// borrow the units, operations and formation caches owned by StartingGrants.
class HotseatUnits final : public SkipTurn::Effects {
    using Id = std::int32_t;
    using Hash = std::uint32_t;
    using Unit = GameCore::Unit::Instance;

    GameCore::City::Placement& cities;
    Initialization::StartingGrants& grants;
    const GameCore::Map::IInstance& map;
    GameCore::Exports::Context& messages;
    PlayerOperations::Effects& effects;
    GameCore::Map::Improvement::Builder& build;
    UnitOperations::Definitions rows{{{SkipTurn::move_to_hash}, {GameCore::Unit::Operations::XP2::BuildImprovement::GetOperationHash()}}};
    UnitOperations::Registry handlers{rows};
    UnitOperations::Cache cache;
    ResourceClimate climate;
    struct Experience {
        PlayerPromotions promotions;
        bool ready = false, notify = false;
        GameCore::Unit::Experience state;
        Experience(Unit& unit, GameCore::Random& random);
    };
    std::map<Unit*, Experience> experience;
    std::vector<Simulation::Movement::Plot> plots;
    std::vector<std::vector<const Simulation::Movement::Unit*>> occupants;

    struct Actor {
        Unit& unit;
        Simulation::Movement::Player& player;
        Simulation::Movement::Unit& moving;
        GameCore::Formation::Instance& group;
        SkipTurn::Context context;
        SkipTurn::FormationState formation;
        GameCore::Rules::Players::Shared::Instance placement;
        GameCore::Formation::Movement paths{{false, true}};
        SkipTurn::MoveServices services;
        GameCore::Unit::Operations::Manager manager;
        TurnUnit turn;
        UnitActivation maintenance;
        UnitStart start;

        Actor(HotseatUnits&, Unit&, CityTransfer::Roster&);
    };
    std::map<Id, Actor> actors;
    GameCore::Unit::Operations::Manager* find(Id, Hash);
    const Simulation::Movement::Plot& tile(PlotCoord);
    Simulation::Movement::Occupants stack(PlotCoord, Id layer);
    std::optional<bool> CanStartOperation(Id, Id, Id) override;
    void Send(Id, Hash, SkipTurn::Event) override;
    void ProcessPending() override;
    void UpdateEndTurnBlockingState(Id id) override;

public:
    HotseatUnits(GameCore::Map::Improvement::Builder&, GameCore::Exports::Context&, PlayerOperations::Effects&, std::int32_t mining);
    void add(CityTransfer::Roster&, const GameCore::City::Instance&);
    bool improve(Id, Hash, Id type);
    bool move(Id, Hash, Id plot);
    void inspect(Id, std::ostream&) const;
};

} // namespace Simulation
