#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include <cstdint>

namespace Simulation {
struct TurnUnit;
namespace RangedOperations { struct Actor; }
namespace CoastalRaid { struct Modifiers; }
namespace Movement { struct Unit; }
namespace Combat { struct MeleeUnit; }
}

namespace GameCore::Unit {

// Borrow all parts of a single unit's combat modifiers for the full reset.
// The actor's maintenance record supplies the turn, health and movement views.
struct CombatModifiers {
    Simulation::RangedOperations::Actor& actor;
    Simulation::CoastalRaid::Modifiers& raid;
    void Reset();

public:
    // XP2 declaration 0x2c2c780
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

namespace Simulation::Combat {

void SetCaptureCombatUnits(CoastalRaid::Modifiers&, bool);
[[nodiscard]] bool CanForceRetreat(const RangedOperations::Actor&);
[[nodiscard]] std::int32_t GetAntiAirStrengthModifier(const RangedOperations::Actor&);
[[nodiscard]] std::int32_t GetRangedStrengthModifier(const TurnUnit&);

} // namespace Simulation::Combat
