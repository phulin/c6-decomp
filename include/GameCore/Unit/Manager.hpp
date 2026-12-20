#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Player/ComponentID.hpp"

#include "GameCore/City/WorkerCityID.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Pathfinder/PathCache.hpp"
#include "Simulation/Movement/Types.hpp"
#include "Simulation/Initialization/Types.hpp"

namespace GameCore::City { struct Placement; }
namespace Simulation { struct TurnDistrict; }

namespace GameCore::Map::Route { class Manager; }
namespace Simulation::Terrain { struct Edges; }
namespace Simulation::UnitLifetime {

using Initialization::Id;

// Reuse the signed 16-bit player and component type and unsigned 32-bit ID.
using Component = GameCore::Player::ComponentID;
inline const Component empty{};
[[nodiscard]] Component GetComponentID(const GameCore::Unit::Instance&);
void RemovePromotableUnit(GameCore::Reporting::Notification::PromoteUnit&, Component);

using Pairings = GameCore::ObjectPairing::Manager;

struct District {
    WorkerCityID city;
    TurnDistrict& state;
    bool siege_protection = false;
};

}

namespace GameCore::Unit {

struct MovementNode {
    GameCore::Pathfinder::ResultNode result;
    std::int16_t exit_source = -1, entry_source = -1;
    MovementNode();
    void Copy(const GameCore::Pathfinder::ResultNode&);

public:
    // XP2 declaration 0x26b1700
    MovementNode(MovementNode&&) noexcept;
    MovementNode(const MovementNode&) = default;
    MovementNode& operator=(const MovementNode&) = default;
    MovementNode& operator=(MovementNode&&) = default;
};

} // namespace GameCore::Unit

namespace Simulation::UnitLifetime {

struct PathInputs {
    const GameCore::Map::Player::Visibility::Instance& sight;
    std::span<const Terrain::Edges> edges;
    const GameCore::Map::Route::Manager& routes;
    // Bind the actor's const MoveExecution::TestMoveTo overload.
    std::function<Id(GameCore::Pathfinder::ResultNodeArray*, PlotCoord, std::uint32_t)> test_move;
};

}

namespace GameCore::Unit {

// One per game. Bind the same player, placement and formation stores used
// by founding. Immediate destruction invalidates the unit and its components.
struct Manager : CManager, Simulation::Combat::DeathEffects {
    GameCore::City::Placement& world;
    Simulation::UnitLifetime::Pairings& GetPairings();
private:
    std::unique_ptr<Simulation::UnitLifetime::Pairings> standalone_pairings;
public:
    // City-center plot index -> resolved valid district component.
    std::map<Simulation::UnitLifetime::Id, Simulation::UnitLifetime::District> districts{};
    std::function<bool(Simulation::UnitLifetime::Id owner, Simulation::Movement::Id formation, Simulation::PlotCoord)> in_zoc{};
    std::function<bool(Simulation::UnitLifetime::Id owner, Simulation::PlotCoord)> best_defender{}, enemy_or_zoc{};
    std::function<bool(const Instance&)> auto_siege{};
    std::function<bool(Simulation::UnitLifetime::Id owner, Simulation::UnitLifetime::Id other)> at_war{};
    std::function<void(Simulation::WorkerCityID, bool)> report_siege{};

    explicit Manager(GameCore::City::Placement&);
    [[nodiscard]] virtual EraTypes GetEra(Definition::UnitReference) const;
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, GameCore::Game::CreateComponentFunc);
    static std::unique_ptr<Manager> CreateComponent(GameCore::City::Placement&);
    void Initialize(GameCore::Game::IInstance*) override;
    void Uninitialize() override;
    void Reset();
    void ChangeMovesRemaining(const Instance&, Simulation::UnitLifetime::Id whole_moves);
    void FinishMoves(const Instance&);
    // Header IDs and decoded member values stand in for the binary archive.
    Instance* CreateUnit(GameCore::Player::ComponentID, const std::function<void(Instance&, Simulation::Movement::Unit&)>& load);
    bool DestroyUnit(GameCore::Player::ComponentID);
    GameCore::Formation::Instance* CreateFormation(GameCore::Player::ComponentID, const std::function<void(GameCore::Formation::Instance&)>& load);
    bool DestroyFormation(GameCore::Player::ComponentID);
    bool GetMoveToPath(GameCore::Player::ComponentID, std::uint32_t destination, std::vector<MovementNode>& nodes,
                       std::vector<Simulation::UnitLifetime::Id>& crossings, const Simulation::UnitLifetime::PathInputs&) const;

    [[nodiscard]] Instance* Create(Simulation::UnitLifetime::Id owner, Simulation::Initialization::Hash type, Simulation::UnitLifetime::Id x, Simulation::UnitLifetime::Id y,
                                       Simulation::Initialization::Hash city = Simulation::Initialization::none);
    [[nodiscard]] Instance* EditUnit(GameCore::Player::ComponentID) const;
    [[nodiscard]] bool IsBesieged(const Simulation::UnitLifetime::District&, Simulation::PlotCoord) const;
    void SetSiegeStatus(Simulation::UnitLifetime::District&, bool);
    void CheckSiegePlot(Simulation::PlotCoord center, Simulation::UnitLifetime::Id owner, const GameCore::Map::IInstance::Plot&);
    void CheckForSiegeNear(Simulation::PlotCoord center, Simulation::UnitLifetime::Id owner);
    bool DestroyUnit(Instance*, bool delay);
    bool Kill(Instance*, bool delay, Simulation::UnitLifetime::Id player);
    void Kill(Simulation::Combat::MeleeUnit&, bool delay, Simulation::UnitLifetime::Id player) override;
    bool DoDelayedDeath(Instance&);

public:
    ~Manager() override;
};

} // namespace GameCore::Unit
