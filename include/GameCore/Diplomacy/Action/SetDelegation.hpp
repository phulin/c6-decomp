#pragma once

#include "GameCore/Diplomacy/Action/Instance.hpp"

#include <memory>

namespace GameCore::Diplomacy::Action {

struct SetDelegation : Instance {
    static constexpr Simulation::Diplomacy::Id action_type = 0xc08d3473;
    bool m_bState = false;

    explicit SetDelegation(Types::Type);
    ~SetDelegation() override;
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    static std::unique_ptr<Instance> Create(Types::Type);
    static Simulation::Diplomacy::ActionValue CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled);
};

} // namespace GameCore::Diplomacy::Action
