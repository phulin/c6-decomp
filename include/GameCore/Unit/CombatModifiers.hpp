#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include <cstdint>

namespace Simulation {
struct TurnUnit;
namespace RangedOperations { struct Actor; }
namespace CoastalRaid { struct Modifiers; }
namespace UnitPillage { struct Modifiers; }
namespace Movement { struct Unit; }
namespace Combat { struct MeleeUnit; }
}

namespace GameCore::Unit {

// Borrow all parts of a single unit's combat modifiers for the full reset.
// The actor's maintenance record supplies the turn, health and movement views.
struct CombatModifiers {
    Simulation::RangedOperations::Actor& actor;
    Simulation::CoastalRaid::Modifiers& raid;
    Simulation::UnitPillage::Modifiers& pillage;
    void Reset();

public:
    // XP2 declaration 0x2c2c780
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

namespace Simulation::Combat {

void SetAdvancedPillaging(UnitPillage::Modifiers&, bool);
void SetCaptureCombatUnits(CoastalRaid::Modifiers&, bool);
void SetBypassWalls(RangedOperations::Actor&, bool);
void SetEnableWallAttack(RangedOperations::Actor&, bool);
void SetCannotAttack(RangedOperations::Actor&, bool);
void SetIgnoreRangedVsDistrictPenalty(RangedOperations::Actor&, bool);
void SetForceRetreat(RangedOperations::Actor&, bool);
[[nodiscard]] bool CanForceRetreat(const RangedOperations::Actor&);
void ChangeAntiAirStrengthModifier(RangedOperations::Actor&, std::int32_t delta);
[[nodiscard]] std::int32_t GetAntiAirStrengthModifier(const RangedOperations::Actor&);
[[nodiscard]] std::int32_t GetRangedStrengthModifier(const TurnUnit&);
void ChangeWMDFalloutResistance(TurnUnit&, std::int32_t delta);
void ChangeWaterDamageResistance(TurnUnit&, std::int32_t delta);

} // namespace Simulation::Combat
