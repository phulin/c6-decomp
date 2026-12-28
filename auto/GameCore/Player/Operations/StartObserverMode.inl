#pragma once
#include "GameCore/Player/Operations/StartObserverMode.hpp"
namespace GameCore::Player::Operations {
inline StartObserverMode::StartObserverMode() {
    m_eOperationType = Types::TypeHash::START_OBSERVER_MODE;
}
}
