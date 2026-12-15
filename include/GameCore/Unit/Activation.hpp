#pragma once

#include "GameCore/Reporting/Notification/PromoteUnit.hpp"
#include "Simulation/PlayerDecisions.hpp"
#include "GameCore/Game/Climate/ResourceConsumed.hpp"
#include "GameCore/Player/Resources.hpp"
#include "Simulation/TurnUnit.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <vector>

namespace GameCore::Player { struct TurnManager; }
namespace Simulation { class TurnEffects; }
namespace Simulation::Initialization { struct Initializer; struct GrantPlayer; }
namespace Simulation::CityTransfer { struct Roster; }

namespace Simulation {

struct ClimateFuel {
    std::int32_t power, co2_per_kwh;
};

// One per game. The player reductions use native usage indices, including 3 for units.
struct ResourceClimate {
    std::map<std::int32_t, ClimateFuel> definitions{};
    std::map<std::int32_t, std::array<std::int32_t, 4>> reductions{};
    std::int32_t unit_percent = 50, speed_percent = 100;
    bool generating = false;
    std::vector<GameCore::Game::Climate::ResourceConsumed> consumed{};
    std::array<std::int32_t, 4> co2_by_usage{};
    // Event 0x0d7c38a3, player, resource, original whole amount.
    std::function<void(std::int32_t, std::int32_t, std::int32_t)> report{};

    const Initialization::Initializer* roster = nullptr;
    [[nodiscard]] std::int32_t GetCO2GenerationReduction(std::int32_t player, std::int32_t usage) const;
    void ConsumeResource(std::int32_t player, std::int32_t resource, std::int32_t amount,
                         std::int32_t usage, bool major);
    void ResetPlayerTurnResourceConsumption(std::int32_t player);
};

struct UnitMaintenance {
    TurnUnit& unit;
    bool ignore = false;
    bool hidden_visibility_forfeited = false;

    // Movement consumes the effective value. Keep the underlying ability
    // while the unit has temporarily forfeited concealment.
    bool hidden_visibility = unit.movement.hidden_visibility;

    void SetHiddenVisibility(bool value) noexcept;
    void SetForfeitHiddenVisibility() noexcept;
    [[nodiscard]] bool HasHiddenVisibility() const noexcept;
    void SetIgnoreResourceMaintenance(bool value) noexcept;
    [[nodiscard]] bool GetIgnoreResourceMaintenance() const noexcept;
    [[nodiscard]] std::int32_t GetFuelStrengthReductionModifier() const noexcept;
    void SetFuelStrengthReductionModifier(std::int32_t value) noexcept;
};

// Resolved Unit -> Unit_XP2 -> Resource join. The report reference is separate.
struct UnitFuel {
    std::int32_t resource, amount;
    std::optional<std::int32_t> reference{};
};

struct UnitActivation {
    std::int32_t owner;
    ResourceClimate& climate;
    std::map<Simulation::Movement::Id, UnitMaintenance> units{};
    std::map<std::int32_t, UnitFuel> definitions{};
    std::vector<std::int32_t> demand{};
    std::int32_t max_reduction = 20;
    std::function<bool(std::int32_t)> observer_can_see{};
    // Event 0x45b517d6, live unit and resource reference before localization.
    std::function<void(TurnUnit&, std::int32_t)> report_shortage{};

    [[nodiscard]] std::int32_t GetResourceDemandPerTurn(std::int32_t resource) const;
    void DoTurnActivate(GameCore::Player::TurnManager&, GameCore::Player::Resources&, const ResourceEffects&);
};

struct AlertSight {
    const GameCore::Map::IInstance& map;
    // Resolve layer-zero occupants in plot order, including null entries.
    std::function<std::span<TurnUnit* const>(PlotCoord)> occupants;
    std::function<bool(std::int32_t, const TurnUnit&)> visible;
    std::function<bool(std::int32_t, std::int32_t)> at_war;
};

struct UnitStartActor {
    TurnUnit& unit;
    GameCore::Unit::Operations::Manager& operations;
    bool can_promote = false, notify_needed = false;
    std::vector<std::int32_t> sight_plots{};

    [[nodiscard]] bool CanPromote() const noexcept;
    [[nodiscard]] bool BaseTurnStartCheck() const noexcept;
    [[nodiscard]] bool HealCannotHealThisTerritory() const;
    [[nodiscard]] bool RestRepairCannotHealThisTerritory() const;
    bool HealTurnStartCheck();
    bool RestRepairTurnStartCheck();
    [[nodiscard]] bool IsEnemyVisible(const AlertSight&) const;
    static bool AlertTurnStartCheck(UnitStartActor*, const AlertSight&);
};

// The later start-of-turn pass shares the Unit, operation queue and healing
// queries with movement and end-of-turn upkeep. Promotion type 0x2ba6e111.
struct UnitStart {
    std::map<Simulation::Movement::Id, UnitStartActor> actors{};
    const AlertSight* sight = nullptr;
    std::function<bool(UnitStartActor&, std::uint32_t hash)> other_handler{};
    // Providers are required when reached. Create uses false and no arguments.
    std::function<GameCore::Reporting::Notification::PromoteUnit*(std::int32_t owner)> find_promotion{}, create_promotion{};
    std::function<void(std::int32_t owner, GameCore::Reporting::Notification::PromoteUnit&)> send_promotion{};

    // The live roster owns the visit order, queues and promotion flags.
    // Actors borrow the same units and supply operation services and healing queries.
    Initialization::GrantPlayer* roster = nullptr;
    TurnEffects* effects = nullptr;
    void Bind(CityTransfer::Roster&, TurnEffects&);
    [[nodiscard]] const UnitStartActor& Actor(Simulation::Movement::Id) const;
    void GetUnitCounts(bool human, UnitCounts&) const;
    void TurnStartCheck(Simulation::Movement::Id);
    void CheckPromoteNotification(Simulation::Movement::Id);
};

}  // namespace Simulation
