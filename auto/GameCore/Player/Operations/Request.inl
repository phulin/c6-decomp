#pragma once
#include "GameCore/Player/Operations/Request.hpp"
namespace GameCore::Player::Operations {
inline Request::Request() : m_eType(Types::INVALID), m_eInsertMode(APPEND) {}
}
namespace GameCore::Player::Operations {
inline ParameterMap & Request::EditParameters() {
    return m_kParameters;
}
}
namespace GameCore::Player::Operations {
inline const ParameterMap & Request::GetParameters() const {
    return m_kParameters;
}
}
