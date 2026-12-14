#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player::Operations {

class Request {
public:
    // XP2 declaration 0x203b620
    ~Request();
private:
    GameCore::Player::Operations::Types::TypeHash m_eType;  // 0x0
    xp2::Type<"GameCore::Player::Operations::Request::InsertMode"> m_eInsertMode;  // 0x4
    GameCore::Player::Operations::ParameterMap m_kParameters;  // 0x8
};

} // namespace xp2::GameCore::Player::Operations
