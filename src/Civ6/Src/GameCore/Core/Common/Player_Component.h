#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class IInstance; }

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

namespace GameCore::Player::Component {

class IInstance : public CoreComponent<GameCore::Player::IInstance> {
public:
    // XP2 declaration 0x2a65360
    IInstance();
    // XP2 declaration 0x2a65380
    // XP2 declaration 0x2a65390
    virtual ~IInstance();
};

} // namespace GameCore::Player::Component

namespace GameCore::Player::Component { class IInstance; }

namespace GameCore::Player::Component {

using ComponentPtr = std::unique_ptr<GameCore::Player::Component::IInstance, std::default_delete<GameCore::Player::Component::IInstance> >;

} // namespace GameCore::Player::Component
