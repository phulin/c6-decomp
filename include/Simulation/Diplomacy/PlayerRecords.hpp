#pragma once

#include "Simulation/Diplomacy/Types.hpp"

namespace Simulation::Diplomacy {

struct Message {
    bool kudo;
    Int other;
    Id reason;
    bool alternate;
    bool operator==(const Message&) const = default;
};

[[nodiscard]] Id GetPromiseType(Id reason);

struct VisibilityAddition {
    Int amount, source, origin;
    bool operator==(const VisibilityAddition&) const = default;
};

struct DiploActionPrereqOverride {
    Int action, civic, tech;
};

[[nodiscard]] Int GetPromiseComplianceAllowanceTurns(Id type);
[[nodiscard]] Int GetPromiseCompletionTurns(Id type);
[[nodiscard]] Int GetNumberOfTurnsIncurionIsRemembered(Id type);

struct PlayerDiploInitParameters {
    bool scratch, serialization;
    PlayerDiploInitParameters();
};

struct DiplomaticYieldModifier {
    Int source, turns, yield, amount;
    bool stack;
    bool operator==(const DiplomaticYieldModifier&) const = default;
};
struct DiplomaticMovementModifier { Int source, turns, amount; };
struct DiplomaticCombatModifier { Int source, turns, amount; bool religious; };

} // namespace Simulation::Diplomacy
