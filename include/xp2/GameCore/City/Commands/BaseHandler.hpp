#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City::Commands {

class BaseHandler {
public:
    // XP2 declaration 0x2705d00
    // XP2 declaration 0x2819470
    virtual ~BaseHandler();
    // XP2 declaration 0x28198c0
    BaseHandler();
private:
    GameCore::CityCommandTypes m_eCommandType;  // 0x8
    unsigned int m_uiCommandTypeHash;  // 0xc
};

} // namespace xp2::GameCore::City::Commands
