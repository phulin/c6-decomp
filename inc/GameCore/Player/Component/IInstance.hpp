#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class IInstance; }

#include "CoreComponent.hpp"

namespace GameCore::Player::Component {

class IInstance : public CoreComponent<GameCore::Player::IInstance> {
public:
    // XP2 declaration 0x2a65360
    IInstance() = default;
    // XP2 declaration 0x2a65380
    // XP2 declaration 0x2a65390
    virtual ~IInstance() = default;
};

} // namespace GameCore::Player::Component
