#pragma once
#include "GameCore/Messages/GenericUnitMessage.hpp"
inline bool GameCore::Messages::GenericUnitMessage::GetUnreadiesTurn() const {
    return true;
}
