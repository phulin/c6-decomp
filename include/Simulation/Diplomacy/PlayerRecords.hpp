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

[[nodiscard]] Int GetPromiseComplianceAllowanceTurns(Id type);
[[nodiscard]] Int GetPromiseCompletionTurns(Id type);
[[nodiscard]] Int GetNumberOfTurnsIncurionIsRemembered(Id type);

struct PlayerDiploInitParameters {
    bool scratch, serialization;
    PlayerDiploInitParameters();
};

} // namespace Simulation::Diplomacy
