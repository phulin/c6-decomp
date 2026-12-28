#pragma once
#include "GameCore/Player/Operations/BaseHandler.hpp"
namespace GameCore::Player::Operations {
}
inline void GameCore::Player::Operations::BaseHandler::Start() {
}
namespace GameCore::Player::Operations {
inline Types::TypeHash BaseHandler::GetType() const {
    return m_eOperationType;
}
}
