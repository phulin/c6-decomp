#pragma once
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_BaseHandler.h"
namespace GameCore::Player::Operations {
}
inline void GameCore::Player::Operations::BaseHandler::Start() {
}
namespace GameCore::Player::Operations {
inline Types::TypeHash BaseHandler::GetType() const {
    return m_eOperationType;
}
}
