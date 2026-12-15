#pragma once

#include "Simulation/Combat/MeleeUnit.hpp"
#include "Simulation/Combat/Healing.hpp"
#include "Simulation/Movement/Unit.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"

#include <cstdint>
#include <optional>

namespace Simulation {

struct UnitEndPlot {
    std::int32_t index;
    bool water = false;
    std::int32_t fallout_turns = 0;
    std::optional<std::int32_t> fallout_turn{}; // plot property 0x170a779f
};

// Borrow the same movement, combat and operation records used during play.
// The host refreshes the plot and resolved healing inputs when the unit moves.
struct TurnUnit {
    Simulation::Movement::Unit& movement;
    Combat::MeleeUnit& health;
    SkipTurn::Operations& operations;
    Combat::HealingContext healing{};
    UnitEndPlot* plot = nullptr;
    PlotCoord location{-9999, -9999};
    std::int32_t type = -1, hero_class = -1;
    bool human = false;
    std::int32_t& fallout_resistance = health.fallout_resistance;
    std::int32_t& water_resistance = health.water_resistance;
    std::optional<std::int32_t> lifespan{};       // 0xb16c65f9
    std::optional<std::int32_t>& movement_plot = movement.movement_plot;

    std::int32_t& ranged_modifier = health.ranged_modifier;
    std::int32_t hero_strength_per_turn = 0; // 0xa5429035
    bool hero_fortify = false; // 0xe222b493

    [[nodiscard]] bool IsDelayedDeath() const noexcept;
    [[nodiscard]] std::uint32_t GetActivityType() const noexcept;
    [[nodiscard]] bool IsAutomated() const noexcept;
    [[nodiscard]] std::int32_t GetWMDFalloutResistance() const noexcept;
    [[nodiscard]] std::int32_t GetWaterDamageResistance() const noexcept;
    void SetEligibleToHeal(bool eligible) noexcept;
    void Heal(Combat::HealthEffects& effects);
};

enum class UnitLoss { fallout, water, expired, hero_expired };

struct UnitLossNotification {
    Simulation::Movement::Id unit;
    UnitLoss cause;
    std::uint32_t type;
    std::int32_t owner;
    PlotCoord location;
    std::optional<std::int32_t> hero_class{};
};

struct UnitEndEffects : Combat::HealthEffects {
    using Id = Simulation::Movement::Id;

    virtual std::int32_t WaterDamage() const = 0;
    virtual std::int32_t FalloutDamage() const = 0;
    virtual TurnUnit& FindUnit(Id id) = 0;
    virtual void ReportUnit(Id id, std::uint32_t type, std::optional<std::int32_t> value = {}) = 0;
    virtual void NotifyLoss(UnitLossNotification notification) = 0;
    virtual void SignalProperty(Id id, std::uint32_t key) = 0;
    virtual void UnitTakeMovementDamage(Id id, std::int32_t plot) = 0;
    virtual void EndHeroTurn(Id id) = 0;
    virtual void ReportActivity(Id id, std::uint32_t activity) = 0;
    virtual void Destroy(Id id) = 0;
};

} // namespace Simulation
