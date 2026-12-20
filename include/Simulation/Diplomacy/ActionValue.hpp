#pragma once

#include "GameCore/Diplomacy/Action/Instance.hpp"

#include <span>

namespace GameCore::Diplomacy::Statement { struct Instance; }

namespace Simulation::Diplomacy {

// Session queues and external callbacks retain a copy after the registered
// action is released. Only the active payload is copied by each subclass.
struct ActionValue final : GameCore::Diplomacy::Action::Instance {
    using Instance::Instance;
    ActionValue() = default;
    explicit ActionValue(const Instance& base);
    bool enabled = false, alternate = false;
    Int parameter = -1, duration = -1;
    Fields result{};

    ActionValue Snapshot() const override;
    bool operator==(const ActionValue&) const = default;

    void DelegationToVariants(Simulation::Diplomacy::ActionFields&) const;
    void DelegationFromVariants(const Simulation::Diplomacy::ActionFields&);
    void FriendToVariants(Simulation::Diplomacy::ActionFields&) const;
    void FriendFromVariants(const Simulation::Diplomacy::ActionFields&);
    void PromiseToVariants(Simulation::Diplomacy::ActionFields&) const;
    void PromiseFromVariants(const Simulation::Diplomacy::ActionFields&);
    void WarToVariants(Simulation::Diplomacy::ActionFields&) const;
    void WarFromVariants(const Simulation::Diplomacy::ActionFields&, std::span<const Simulation::Diplomacy::Id> wars);
    void ResultToVariants(Simulation::Diplomacy::ActionFields&) const;
    void ResultFromVariants(const Simulation::Diplomacy::ActionFields&);
    static ActionValue CreateResult(const GameCore::Diplomacy::Statement::Instance&);
};

} // namespace Simulation::Diplomacy
