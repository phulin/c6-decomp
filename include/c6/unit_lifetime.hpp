#pragma once

#include "c6/found_city.hpp"
#include "c6/game_components.hpp"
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

#if 0 // XP2 scaffold
// GameCore::Unit::MovementNode
public:
    // XP2 declaration 0x26b1700
    MovementNode(GameCore::Unit::MovementNode &&);
    // No separate body
    const GameCore::Unit::MovementNode * GetTurnDest(int) const;
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::CManager
public:
    // XP2 declaration 0x26b0bf0
    Manager();
    // XP2 declaration 0x26b1210
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2c158d0
    static const char * GetTypeName(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2c15930
    static const char * GetTypeName(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2c15960
    static const char * GetOwnerName(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2c159b0
    static const char * GetOwnerName(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2c15a00
    static const char * GetOwnerCivilizationAdjective(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2c15a50
    static const char * GetOwnerCivilizationAdjective(const GameCore::Player::ComponentID & kID);
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Manager
public:
    // XP2 declaration 0x26aee30
    // XP2 declaration 0x26aee40
    virtual ~Manager();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace c6::unit_lifetime
