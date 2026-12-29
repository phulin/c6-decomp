#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Configuration::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Configuration::Player {

// XP2 declaration 0x28ec360
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Configuration::Player::Instance & readFrom);
// XP2 declaration 0x28ec380
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Configuration::Player::Instance & writeTo);

} // namespace GameCore::Configuration::Player
