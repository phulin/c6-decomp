#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Cache::Game::EventStream {

enum class Type : uint { GAME = static_cast<uint>(-364829753), GAME_PAUSE = 375721108, GAME_PROPERTY = 2079628353, };

} // namespace GameCore::Cache::Game::EventStream
