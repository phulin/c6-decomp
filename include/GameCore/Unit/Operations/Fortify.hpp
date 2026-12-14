#pragma once

#include "GameCore/Unit/Operations/SkipTurn.hpp"

#include <cstdint>

namespace Simulation::Fortify {

inline constexpr std::uint32_t heal = 0xb29e7722;
inline constexpr std::uint32_t sentry = 0xd0aed661;
inline constexpr std::uint32_t fortify_hash = 0xd3a6f7e8;

// Unit strengths are the resolved GetCombat(false), ranged and bombard values.
[[nodiscard]] bool IsCombat(const Simulation::Movement::Unit&);
[[nodiscard]] bool NoDefensiveBonus(const Simulation::Movement::Unit&);
[[nodiscard]] bool IsEverFortifyable(const Simulation::Movement::Unit&);
[[nodiscard]] bool IsFortifyable(const Simulation::Movement::Unit&);
[[nodiscard]] bool IsWaiting(const Simulation::Movement::Unit&);

[[nodiscard]] std::int32_t GetFortifyTurns(const SkipTurn::Operations&);
void SetFortifyTurns(SkipTurn::Operations&, std::int32_t turns);

// Per invocation of the operation manager's Continue, separate from the unit.
// Linux XP2 RVA 0x2da3200 (default member initialization)
struct ProcessingData {
    std::int32_t steps = 0;
    std::int32_t eta = 0;
    PlotCoord last_valid_location{-9999, -9999};
    bool done = false;
    bool segment_done = false;
    bool action = false;
    bool teleported = false;

    bool operator==(const ProcessingData&) const = default;
};

// The Fortify handler only. The caller handles queue, activation and scheduling.
struct Handler {
    Simulation::Movement::Unit& unit;
    SkipTurn::Operations& operations;
    const SkipTurn::Context& context;
    SkipTurn::Effects& effects;
    // Optional live bindings for queue dispatch and combat.
    const GameCore::Unit::Operations::Manager* manager = nullptr;
    std::int32_t* combat_turns = nullptr;

    [[nodiscard]] bool CanStart() const;
    void Start();
    [[nodiscard]] bool Update(ProcessingData&);
    [[nodiscard]] bool CheckComplete(ProcessingData&, std::int32_t turn_max = 2);
};

}  // namespace Simulation::Fortify
