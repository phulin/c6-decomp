#pragma once

#include "GameCore/Player/NotificationID.hpp"
#include "Serialization/Stream.hpp"


namespace Serialization {
OStream& operator<<(OStream& stream, const GameCore::Player::NotificationID& value);
IStream& operator>>(IStream& stream, GameCore::Player::NotificationID& value);
} // namespace Serialization
