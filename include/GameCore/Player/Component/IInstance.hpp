#pragma once

#include "CoreComponent.hpp"
#include "Simulation/Component.hpp"

namespace GameCore::Player { struct IInstance; }

namespace GameCore::Player::Component {

struct IInstance : CoreComponent<GameCore::Player::IInstance>, public Simulation::Components::Component {
    IInstance();
    // XP2 declaration 0x2a65390
    ~IInstance() override;
    using Simulation::Components::Component::Initialize;
    void Initialize(GameCore::Player::IInstance*) override = 0;
    void Uninitialize() override = 0;
};

} // namespace GameCore::Player::Component
