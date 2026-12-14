#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/Commands/XP1/Purchase.hpp"

namespace xp2::GameCore::City::Commands::XP2 {

class Purchase : public GameCore::City::Commands::XP1::Purchase {
public:
    // XP2 declaration 0x2704f60
    static GameCore::City::Commands::XP2::Purchase * Create();
    // XP2 declaration 0x2704fd0
    Purchase();
    // XP2 declaration 0x2705d10
    virtual ~Purchase();
};

} // namespace xp2::GameCore::City::Commands::XP2
