#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/Operations/CreateHandlerFunc.hpp"
#include "GameCore/Player/Operations/Types/TypeHash.hpp"
#include "String/BasicA.hpp"
#include "String/BasicT.hpp"

namespace GameCore::Player::Operations {

struct HandlerEntry {
    GameCore::Player::Operations::Types::TypeHash m_uiID;
    ::String::BasicA m_szID;
    GameCore::Player::Operations::CreateHandlerFunc m_kCreator;
};

} // namespace GameCore::Player::Operations
