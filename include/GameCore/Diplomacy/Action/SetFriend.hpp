#pragma once

#include "GameCore/Diplomacy/Action/Instance.hpp"

#include <memory>

namespace GameCore::Diplomacy::Action {

struct SetFriend : Instance {
    static constexpr Simulation::Diplomacy::Id action_type = 0xc0b4a8bf;
    bool m_bState = false;
    bool m_bStopAsking = false;

    explicit SetFriend(Types::Type);
    ~SetFriend() override;
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    static std::unique_ptr<Instance> Create(Types::Type);
    static Simulation::Diplomacy::ActionValue CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled, bool ignored);
};

} // namespace GameCore::Diplomacy::Action
