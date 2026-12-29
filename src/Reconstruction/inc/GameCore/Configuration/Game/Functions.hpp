#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Configuration::Game { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Configuration::Game {

// XP2 declaration 0x28e5640
GameCore::Configuration::Game::Instance & EditInstance();
// XP2 declaration 0x28e5630
const GameCore::Configuration::Game::Instance & GetInstance();
// XP2 declaration 0x28e5970
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Configuration::Game::Instance & readFrom);
// XP2 declaration 0x28e5a10
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Configuration::Game::Instance & writeTo);

} // namespace GameCore::Configuration::Game
