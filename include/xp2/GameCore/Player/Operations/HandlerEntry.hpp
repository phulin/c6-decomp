#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player::Operations {

class HandlerEntry {
public:
    // XP2 declaration 0x2b598f0
    HandlerEntry();
    // XP2 declaration 0x2b59a30
    GameCore::Player::Operations::HandlerEntry & operator=(const GameCore::Player::Operations::HandlerEntry &);
    // XP2 declaration 0x2b59a70
    ~HandlerEntry();
private:
    GameCore::Player::Operations::Types::TypeHash m_uiID;  // 0x0
    String::BasicA m_szID;  // 0x8
    GameCore::Player::Operations::CreateHandlerFunc m_kCreator;  // 0x10
};

} // namespace xp2::GameCore::Player::Operations
