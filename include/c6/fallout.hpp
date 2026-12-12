#pragma once

#include "c6/geometry.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <vector>

namespace c6::world {

struct FalloutPlot {
    std::int32_t turns;
    bool prevents_work;
    FalloutPlot();
};

struct Reactor {
    std::int32_t plot, owner, age, last_accident;
    Reactor();
};

struct Fallout {
    using Int = std::int32_t;
    const Map& map;
    std::vector<FalloutPlot> plots{};
    std::vector<Reactor> reactors{};
    Int base_damage = 0, damage_override = -1;
    std::function<void(PlotCoord, Int, bool)> signal{}, report_change{}; // 0x8e5e1e95
    std::function<Int(Int)> revealed_state{};
    std::function<void(PlotCoord, Int)> report_visibility{}; // 0x8cbda9f3

    // XP2 buildings in definition order. No index means the base row was missing.
    struct Building { bool reactor; std::optional<Int> index; };
    std::vector<Building> buildings{};
    std::function<Int(Int)> district_type{};
    std::function<bool(Int)> is_city{};
    // The caller resolves the owning city and dispatches SetPillaged if found.
    std::function<void(Int plot, Int building)> repair{};
    std::function<void(Int)> report_reset{}; // 0x686fdce3

    void OnMapInitialized();
    void Reset();
    void UpdateFallout();
    bool AddFallout(Int plot, Int turns);
    void RemoveFallout(Int plot);
    [[nodiscard]] Int GetFalloutTurnsRemaining(Int plot) const;
    void SetFalloutTurnsRemaining(Int plot, Int turns);
    [[nodiscard]] bool GetFalloutPreventsWork(Int plot) const;
    void SetFalloutPreventsWork(Int plot, bool value);
    [[nodiscard]] bool HasFallout(Int plot) const;
    [[nodiscard]] bool HasFallout(PlotCoord location) const;
    [[nodiscard]] Int GetFalloutDamage() const;
    [[nodiscard]] Int GetFalloutDamageOverride() const;
    void SetFalloutDamageOverride(Int value);

    void UpdateNuclearReactorStatus();
    void AddNuclearReactor(Int plot, Int owner);
    void RemoveNuclearReactor(Int plot);
    [[nodiscard]] bool HasNuclearReactor(Int plot) const;
    [[nodiscard]] Int reactor_building() const;
    void ResetReactorAge(Int plot);
    [[nodiscard]] Int GetReactorAge(Int plot) const;
    void SetReactorAccidentTurn(Int plot, Int turn);
    [[nodiscard]] Int GetReactorCount() const;
    [[nodiscard]] const Reactor* GetReactorByIndex(Int index) const;

private:
    void changed(PlotCoord location, FalloutPlot value) const;
};

} // namespace c6::world
