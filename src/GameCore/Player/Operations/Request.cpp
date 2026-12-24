#include "GameCore/Player/Operations/Request.hpp"

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x203b5d0
Request::Request() : m_eType(Types::INVALID), m_eInsertMode(APPEND) {}

// Linux XP2 RVA 0x26a4d60
ParameterMap & Request::EditParameters() {
    return m_kParameters;
}

// Linux XP2 RVA 0x2b56060
const ParameterMap & Request::GetParameters() const {
    return m_kParameters;
}

} // namespace GameCore::Player::Operations
