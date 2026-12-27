#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Configuration {

enum class GameModeTypes : uint { GAME_MODE_UNKNOWN = 0, SINGLEPLAYER = static_cast<uint>(-379035929), HOTSEAT = 208129763, INTERNET = 1161765858, LAN = 20463770, NETWORKMULTIPLAYER = 130899466, PLAYBYCLOUD = 285185446, CROSSPLAY = static_cast<uint>(-413661464), };

} // namespace GameCore::Configuration
