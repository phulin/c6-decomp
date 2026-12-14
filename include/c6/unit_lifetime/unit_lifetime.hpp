#pragma once

#include "xp2/types.hpp"

#include "c6/found_city/found_city.hpp"
#include "c6/components/game_components.hpp"
#include "c6/improvement_capture.hpp"
#include "c6/unit_activation.hpp"

namespace c6::routes { class Manager; }
namespace c6::terrain { struct Edges; }
namespace c6::unit_lifetime {

using initialization::Id;
using initialization::Occupant;
using initialization::StartingUnit;

// Reuse the signed 16-bit player and component type and unsigned 32-bit ID.
using Component = NotificationTarget;
inline constexpr Component empty{-1, 0, UINT32_MAX};
[[nodiscard]] Component GetComponentID(const StartingUnit&);
void RemovePromotableUnit(PromoteUnit&, Component);

using Pairings = ObjectPairing;

struct District {
    WorkerCityID city;
    TurnDistrict& state;
    bool siege_protection = false;
};

struct MovementNode {
    skip_turn::PathNode result;
    std::int16_t exit_source = -1, entry_source = -1;
    MovementNode();
    void Copy(const skip_turn::PathNode&);

public:
    // XP2 declaration 0x26b1700
    static void Construct(GameCore::Unit::MovementNode &&);
};

struct PathInputs {
    const visibility::Instance& sight;
    std::span<const terrain::Edges> edges;
    const routes::Manager& routes;
    // Bind the actor's const MoveExecution::TestMoveTo overload.
    std::function<Id(skip_turn::PathCache*, PlotCoord, std::uint32_t)> test_move;
    std::function<bool(const StartingUnit&)> can_attack{};
};

// One per game. Bind the same player, placement and formation stores used
// by founding. Immediate destruction invalidates the unit and its components.
struct Manager : combat::DeathEffects, components::Component {
    found_city::World& world;
    Pairings pairings{};
    // City-center plot index -> resolved valid district component.
    std::map<Id, District> districts{};
    std::function<bool(Id owner, movement::Id formation, PlotCoord)> in_zoc{};
    std::function<bool(Id owner, PlotCoord)> best_defender{}, enemy_or_zoc{};
    std::function<bool(const StartingUnit&)> auto_siege{};
    std::function<bool(Id owner, Id other)> at_war{};
    std::function<void(WorkerCityID, bool)> report_siege{};

    explicit Manager(found_city::World&);
    static const Manager* Get(const components::Game&);
    static Manager* Edit(components::Game&);
    static void RegisterComponent(components::Game&, const char*, components::Factory);
    static std::unique_ptr<Manager> CreateComponent(found_city::World&);
    components::Game* game = nullptr;
    void Initialize(components::Game*);
    void Initialize() override { Initialize(world.grants.game.components); }
    void Uninitialize() override;
    void Reset();
    void ChangeMovesRemaining(const StartingUnit&, Id whole_moves);
    void FinishMoves(const StartingUnit&);
    // Header IDs and decoded member values stand in for the binary archive.
    StartingUnit* CreateUnit(NotificationTarget, const std::function<void(StartingUnit&, movement::Unit&)>& load);
    bool DestroyUnit(NotificationTarget);
    movement::Formation* CreateFormation(NotificationTarget, const std::function<void(movement::Formation&)>& load);
    bool DestroyFormation(NotificationTarget);
    bool GetMoveToPath(NotificationTarget, std::uint32_t destination, std::vector<MovementNode>& nodes,
                       std::vector<Id>& crossings, const PathInputs&) const;

    [[nodiscard]] StartingUnit* Create(Id owner, initialization::Hash type, Id x, Id y,
                                       initialization::Hash city = initialization::none);
    [[nodiscard]] StartingUnit* EditUnit(Occupant) const;
    [[nodiscard]] bool IsBesieged(const District&, PlotCoord) const;
    void SetSiegeStatus(District&, bool);
    void CheckSiegePlot(PlotCoord center, Id owner, const Map::Plot&);
    void CheckForSiegeNear(PlotCoord center, Id owner);
    bool DestroyUnit(StartingUnit*, bool delay);
    bool Kill(StartingUnit*, bool delay, Id player);
    void Kill(combat::MeleeUnit&, bool delay, Id player) override;
    bool DoDelayedDeath(StartingUnit&);

public:
    // XP2 declaration 0x26aee30
    // XP2 declaration 0x26aee40
    void Destruct();
};

} // namespace c6::unit_lifetime
