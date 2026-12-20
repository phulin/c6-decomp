#pragma once

#include "Simulation/Diplomacy/Types.hpp"

namespace Simulation::Diplomacy { struct ActionValue; }

namespace Simulation::Diplomacy {

struct PendingAction {
    Id type;
    Int from, to;
    PendingAction(Id type, Int from, Int to);
    PendingAction(const Simulation::Diplomacy::ActionValue& action);
    Id GetType() const;
    Int GetFromPlayer() const;
    Int GetToPlayer() const;
    bool operator==(const PendingAction&) const = default;
};

struct PendingDeal {
    Int first, second;
    PendingDeal(Int from, Int to);
    Int GetFromPlayer() const;
    Int GetToPlayer() const;
    bool operator==(const PendingDeal&) const = default;
};

} // namespace Simulation::Diplomacy
