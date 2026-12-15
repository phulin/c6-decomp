#pragma once

#include "Simulation/Component.hpp"

namespace GameCore::Player::Component {

struct IInstance : Simulation::Components::CorePlayerComponent {
    IInstance();
    ~IInstance() override;

public:
    // XP2 declaration 0x2a65390
    void Destruct();
};

} // namespace GameCore::Player::Component
