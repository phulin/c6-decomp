#pragma once

#include "c6/skip_turn.hpp"

#include <cstdint>

namespace c6::fortify {

inline constexpr std::uint32_t heal = 0xb29e7722;
inline constexpr std::uint32_t sentry = 0xd0aed661;
inline constexpr std::uint32_t fortify_hash = 0xd3a6f7e8;

// Unit strengths are the resolved GetCombat(false), ranged and bombard values.
[[nodiscard]] bool IsCombat(const movement::Unit&);
[[nodiscard]] bool NoDefensiveBonus(const movement::Unit&);
[[nodiscard]] bool IsEverFortifyable(const movement::Unit&);
[[nodiscard]] bool IsFortifyable(const movement::Unit&);
[[nodiscard]] bool IsWaiting(const movement::Unit&);

[[nodiscard]] std::int32_t GetFortifyTurns(const skip_turn::Operations&);
void SetFortifyTurns(skip_turn::Operations&, std::int32_t turns);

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
    movement::Unit& unit;
    skip_turn::Operations& operations;
    const skip_turn::Context& context;
    skip_turn::Effects& effects;
    // Optional live bindings for queue dispatch and combat.
    const skip_turn::Manager* manager = nullptr;
    std::int32_t* combat_turns = nullptr;

    [[nodiscard]] bool CanStart() const;
    void Start();
    [[nodiscard]] bool Update(ProcessingData&);
    [[nodiscard]] bool CheckComplete(ProcessingData&, std::int32_t turn_max = 2);
};

}  // namespace c6::fortify

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::ProcessingData
namespace GameCore::Unit::Operations {
struct ProcessingData {
public:
    int iSteps;  // offset 0x0
    int iETA;  // offset 0x4
    GameCore::PlotCoord kLastValidLocation;  // offset 0x8
    bool bDone;  // offset 0x10
    bool bSegmentDone;  // offset 0x11
    bool bAction;  // offset 0x12
    bool bTeleported;  // offset 0x13
};
}
#endif // XP2 scaffold
