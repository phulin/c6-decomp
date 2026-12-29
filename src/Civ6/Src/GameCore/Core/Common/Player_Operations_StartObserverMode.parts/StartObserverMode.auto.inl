#pragma once
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_StartObserverMode.h"
namespace GameCore::Player::Operations {
inline StartObserverMode::StartObserverMode() {
    m_eOperationType = Types::TypeHash::START_OBSERVER_MODE;
}
}
