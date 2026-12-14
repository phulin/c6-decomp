#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Unit {

class IManager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x26b11f0
    IManager();
    // XP2 declaration 0x26b1220
    virtual ~IManager();
};

} // namespace xp2::GameCore::Unit
