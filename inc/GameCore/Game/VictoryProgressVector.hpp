#pragma once

#include "Libraries.hpp"

#include "GameCore/TeamTypes.hpp"
#include "GameCore/VictoryTypes.hpp"

namespace GameCore::Game {

using VictoryProgressVector = std::vector<std::tuple<GameCore::TeamTypes, GameCore::VictoryTypes, int, int>, std::allocator<std::tuple<GameCore::TeamTypes, GameCore::VictoryTypes, int, int> > >;

} // namespace GameCore::Game
