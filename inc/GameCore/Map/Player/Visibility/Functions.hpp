#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Map/Player/Visibility/Instance.hpp"

namespace GameCore::Map::Player::Visibility {

// XP2 declaration 0x2bba950
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Map::Player::Visibility::Instance::Layer & readFrom);
// XP2 declaration 0x2bba9c0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Map::Player::Visibility::Instance::Layer & writeTo);

} // namespace GameCore::Map::Player::Visibility
