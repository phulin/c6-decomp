#pragma once

#include "c6/blocking.hpp"
#include "c6/stockpile.hpp"
#include "c6/turn.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <vector>

namespace c6::initialization { struct Initializer; struct GrantPlayer; }
namespace c6::city_transfer { struct Roster; }

namespace c6 {

struct ClimateFuel {
    std::int32_t power, co2_per_kwh;
};

struct ResourceConsumed {
    std::int32_t owner, resource;
    // The weighted pair includes CLIMATE_CO2_PERCENT_FROM_UNITS.
    std::int32_t weighted_q8 = 0, turn_weighted_q8 = 0;
    std::int32_t amount_q8 = 0, turn_amount_q8 = 0;
    bool operator==(const ResourceConsumed&) const = default;
};

// One per game. The player reductions use native usage indices, including 3 for units.
struct ResourceClimate {
    std::map<std::int32_t, ClimateFuel> definitions{};
    std::map<std::int32_t, std::array<std::int32_t, 4>> reductions{};
    std::int32_t unit_percent = 50, speed_percent = 100;
    bool generating = false;
    std::vector<ResourceConsumed> consumed{};
    std::array<std::int32_t, 4> co2_by_usage{};
    // Event 0x0d7c38a3, player, resource, original whole amount.
    std::function<void(std::int32_t, std::int32_t, std::int32_t)> report{};

    const initialization::Initializer* roster = nullptr;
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
    std::map<movement::Id, UnitMaintenance> units{};
    std::map<std::int32_t, UnitFuel> definitions{};
    std::vector<std::int32_t> demand{};
    std::int32_t max_reduction = 20;
    std::function<bool(std::int32_t)> observer_can_see{};
    // Event 0x45b517d6, live unit and resource reference before localization.
    std::function<void(TurnUnit&, std::int32_t)> report_shortage{};

    [[nodiscard]] std::int32_t GetResourceDemandPerTurn(std::int32_t resource) const;
    void DoTurnActivate(PlayerTurnManager&, PlayerResources&, const ResourceEffects&);
};

struct AlertSight {
    const Map& map;
    // Resolve layer-zero occupants in plot order, including null entries.
    std::function<std::span<TurnUnit* const>(PlotCoord)> occupants;
    std::function<bool(std::int32_t, const TurnUnit&)> visible;
    std::function<bool(std::int32_t, std::int32_t)> at_war;
};

struct UnitStartActor {
    TurnUnit& unit;
    skip_turn::Manager& operations;
    bool can_promote = false, notify_needed = false;
    std::vector<std::int32_t> sight_plots{};

    [[nodiscard]] bool CanPromote() const noexcept;
    [[nodiscard]] bool BaseTurnStartCheck() const noexcept;
    [[nodiscard]] bool HealCannotHealThisTerritory() const noexcept;
    [[nodiscard]] bool RestRepairCannotHealThisTerritory() const noexcept;
    bool HealTurnStartCheck();
    bool RestRepairTurnStartCheck();
    [[nodiscard]] bool IsEnemyVisible(const AlertSight&) const;
    static bool AlertTurnStartCheck(UnitStartActor*, const AlertSight&);
};

// The later start-of-turn pass shares the Unit, operation queue and healing
// queries with movement and end-of-turn upkeep. Promotion type 0x2ba6e111.
struct UnitStart {
    std::map<movement::Id, UnitStartActor> actors{};
    const AlertSight* sight = nullptr;
    std::function<bool(UnitStartActor&, std::uint32_t hash)> other_handler{};
    // Providers are required when reached. Create uses false and no arguments.
    std::function<PromoteUnit*(std::int32_t owner)> find_promotion{}, create_promotion{};
    std::function<void(std::int32_t owner, PromoteUnit&)> send_promotion{};

    // The live roster owns the visit order, queues and promotion flags.
    // Actors borrow the same units and supply operation services and healing queries.
    initialization::GrantPlayer* roster = nullptr;
    TurnEffects* effects = nullptr;
    void Bind(city_transfer::Roster&, TurnEffects&);
    [[nodiscard]] const UnitStartActor& Actor(movement::Id) const;
    void GetUnitCounts(bool human, UnitCounts&) const;
    void TurnStartCheck(movement::Id);
    void CheckPromoteNotification(movement::Id);
};

}  // namespace c6

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x2bf3fa0
// DWARF Rules_Units.cpp:58; GameCore::Rules::Units::Get()
GameCore::Rules::Units::Instance & GameCore::Rules::Units::Get();
#endif // XP2 scaffold: outside stock declarations
