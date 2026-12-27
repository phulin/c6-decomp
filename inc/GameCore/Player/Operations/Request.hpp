#pragma once

#include "Libraries.hpp"

#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Player/Operations/ParameterMap.hpp"
#include "GameCore/Player/Operations/Types/TypeHash.hpp"

namespace GameCore::Player::Operations {

struct Request {
    enum InsertMode { EXCLUSIVE = 0, PREPEND = 1, APPEND = 2, };
    GameCore::Player::Operations::Types::TypeHash m_eType;
    GameCore::Player::Operations::Request::InsertMode m_eInsertMode;
    GameCore::Player::Operations::ParameterMap m_kParameters;
    // XP2 declaration 0x203b5d0
    Request();
    // XP2 declaration 0x2b56060
    const GameCore::Player::Operations::ParameterMap & GetParameters() const;
    // XP2 declaration 0x26a4d60
    GameCore::Player::Operations::ParameterMap & EditParameters();
};

} // namespace GameCore::Player::Operations
